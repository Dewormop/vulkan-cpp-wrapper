struct Swapchain {
    VkSwapchainKHR handle = nullptr;

    Image::Usage::Value additional_usage;
    VkFormat            format;

    std::vector<::Image> images;

    Window* p_window;

    Result create(Window&, ::Image::Usage::Value additional_usage = 0);

    constexpr Swapchain() {}
    ~Swapchain();

    constexpr Swapchain(Swapchain&&)        noexcept;
    constexpr void operator = (Swapchain&&) noexcept;

    struct Image {
        Result   result;
        ::Image* p_image;
        u32      index;
    };
    Image get_image(Semaphore, u64 timeout = 100);

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->handle == nullptr; }

    constexpr Device& get_device() { return this->p_window->get_device(); }

    constexpr void reset_items();

    private:
    Result get_images(); 
};

constexpr void Swapchain::reset_items() {
    this->handle           = nullptr;
    this->additional_usage = {};
    this->format           = {};
    this->p_window         = nullptr;

    this->images.clear();
}

constexpr Swapchain::Swapchain(Swapchain&& swapchain) noexcept {
    this->handle           = swapchain.handle;
    this->additional_usage = swapchain.additional_usage;
    this->format           = swapchain.format;
    this->p_window         = swapchain.p_window;

    this->images = std::move(swapchain.images);

    swapchain.reset_items();
}

constexpr void Swapchain::operator = (Swapchain&& swapchain) noexcept {
    this->handle           = swapchain.handle;
    this->additional_usage = swapchain.additional_usage;
    this->format           = swapchain.format;
    this->p_window         = swapchain.p_window;

    this->images = std::move(swapchain.images);

    swapchain.reset_items();
}

Result Swapchain::create(Window& window, ::Image::Usage::Value additional_usage) {
    if constexpr (!unsafe_check) if (window.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SWAPCHAIN", "TO FUNCTION \"create\" PASSED TO INVALID WINDOW");
        return Error::InvalidWindow;
    }

    auto surface_info = window.surface.get_info(VK_FORMAT_R8G8B8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, VK_PRESENT_MODE_FIFO_KHR);

    if constexpr (!unsafe_check) if (surface_info.result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SWAPCHAIN", "IN FUNCTION \"create\" FAILED TO GET SURFACE INFO");
        return surface_info.result;
    }

    this->p_window         = &window;
    this->additional_usage = additional_usage;
    this->format           = surface_info.format.surfaceFormat.format;

    VkImageUsageFlags2CreateInfoKHR usage_info {
        .sType = VK_STRUCTURE_TYPE_IMAGE_USAGE_FLAGS_2_CREATE_INFO_KHR,
        .usage = ::Image::Usage::ColorAttachment | additional_usage
    };

    VkSwapchainCreateInfoKHR create_info {
        .sType            = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .pNext            = &usage_info,
        .surface          = window.surface,
        .minImageCount    = surface_info.capabilities.surfaceCapabilities.minImageCount,
        .imageFormat      = surface_info.format.surfaceFormat.format,
        .imageColorSpace  = surface_info.format.surfaceFormat.colorSpace,
        .imageExtent      = window.get_extent(),
        .imageArrayLayers = 1,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .preTransform     = surface_info.capabilities.surfaceCapabilities.currentTransform,
        .compositeAlpha   = VkCompositeAlphaFlagBitsKHR::VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode      = surface_info.present_mode,
        .clipped          = true
    };

    Result result = vkCreateSwapchainKHR(this->get_device(), &create_info, nullptr, &this->handle);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SWAPCHAIN", "FAILED TO CREATE SWAPCHAIN [ ERROR: {} ]", result.get_name());
        this->reset_items();
        return result;
    }

    result = this->get_images();
    if constexpr (!unsafe_check) if (result.is_invalid()) return result;

    return Error::Success;
}

Swapchain::~Swapchain() {
    if (this->is_valid()) {
        vkDestroySwapchainKHR(this->get_device(), this->handle, nullptr);

        this->handle        = nullptr;
        this->additional_usage = {};
    }

    if (this->p_window != nullptr) this->p_window = nullptr;
}

Swapchain::Image Swapchain::get_image(Semaphore semaphore, u64 timeout) {
    if constexpr (!unsafe_check) if (this->is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SWAPCHAIN", "FUNCTION \"get_image\" WAS CALLED BY INVALID SWAPCHAIN");
        return { .result = Error::InvalidSwapchain };
    }

    if constexpr (!unsafe_check) if (semaphore.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SWAPCHAIN", "TO FUNCTION \"get_image\" WAS PASSED INVALID SEMAPHORE");
        return { .result = Error::InvalidSemaphore };
    }

    u32 image_index;
    Result result = vkAcquireNextImageKHR(this->get_device(), this->handle, timeout, semaphore, nullptr, &image_index);

    if (result.is_invalid()) {
        if constexpr (!unsafe_log) if (result != Error::OutOfDateKHR) logger.warning("SWAPHAIN", "IN FUNCTION \"get_image\" FAILED TO GET READY IMAGE [ ERROR: {} ]", result.get_name());
        return { .result = result };
    }

    return { .result = Error::Success, .p_image = &this->images[image_index], .index = image_index };
}

Result Swapchain::get_images() {
    auto images = GetElements::function<GetElements::Usage::WithCheck, VkImage>(vkGetSwapchainImagesKHR, this->get_device(), this->handle);

    if constexpr (!unsafe_check) if (images.result.is_invalid()) {
        if constexpr (!unsafe_log) logger.info("SWAPCHAIN", "IN FUNCTION \"get_images\" FAILED TO GET SWAPCHAIN IMAGES");
        return images.result;
    }

    if (images.elements.size() != this->images.size())
        this->images.resize(images.elements.size());

    for (u64 i = 0; i < images.elements.size(); ++i) {
        this->images[i].reset_items();
        this->images[i].image = images.elements[i];
        this->images[i].subresource_range = {
            .aspectMask     = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = 0,
            .layerCount     = 1
        };
        this->images[i].set_info(this->get_device(), this->p_window->get_extent(), 1, ::Image::Usage::ColorAttachment | this->additional_usage, this->format);
    }

    return Error::Success;
}