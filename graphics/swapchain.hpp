namespace Vulkan {
    struct Swapchain {
        using RecordCallback = void (*)(CommandBuffer&, Image::View&, u32 image_id);

        VkSwapchainKHR handle  = nullptr;
        Queue*         p_queue = nullptr;

        Image::Usage::Value additional_usage;
        Format              format;

        std::vector<Vulkan::Image::View> views;

        Window* p_window;

        constexpr static u32 FramesInFlight = 3;
        u32                  current_frame  = 0;

        CommandBuffers<FramesInFlight> command_buffers;
        Semaphores<FramesInFlight>     image_semaphores;
        Fences<FramesInFlight>         queue_fences;
        Semaphores<0>                  present_semaphores;

        RecordCallback record_callback = nullptr;

        Result create(Window&, Queue&, Vulkan::Image::Usage::Value additional_usage = 0);

        Swapchain() {}
        ~Swapchain();

        constexpr Swapchain(Swapchain&&)        noexcept;
        constexpr void operator = (Swapchain&&) noexcept;

        struct ViewInfo {
            Result       result;
            Image::View* p_handle;
            u32          id;
        };

        void set_record_callback(RecordCallback);
        Result present_image();

        ViewInfo get_view(Semaphore, u64 timeout = 100);

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr; }

        constexpr Device&   get_device()   { return this->p_window->get_device(); }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }
        constexpr Window&   get_window()   { return *this->p_window; }
        constexpr Queue&    get_queue()    { return *this->p_queue; }

        constexpr void reset_items();

        private:
        Result get_images();
    };
};

constexpr void Vulkan::Swapchain::reset_items() {
    this->handle           = nullptr;
    this->additional_usage = {};
    this->format           = {};
    this->p_window         = nullptr;
    this->p_queue          = nullptr;

    this->views.clear();
}

constexpr Vulkan::Swapchain::Swapchain(Swapchain&& swapchain) noexcept {
    this->operator = (std::move(swapchain));
}

constexpr void Vulkan::Swapchain::operator = (Swapchain&& swapchain) noexcept {
    this->handle           = swapchain.handle;
    this->additional_usage = swapchain.additional_usage;
    this->format           = swapchain.format;
    this->p_window         = swapchain.p_window;
    this->p_queue          = swapchain.p_queue;

    this->views = std::move(swapchain.views);

    swapchain.reset_items();
}

Vulkan::Result Vulkan::Swapchain::create(Window& window, Queue& queue, Vulkan::Image::Usage::Value additional_usage) {
    if (window.is_invalid()) {
        logger.warning("SWAPCHAIN : TO FUNCTION \"create\" PASSED TO INVALID WINDOW", "");
        return Error::InvalidWindow;
    }

    auto surface_info = window.surface.get_info(VK_FORMAT_R8G8B8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR, VK_PRESENT_MODE_FIFO_KHR);

    if (surface_info.result.is_invalid()) {
        logger.warning("SWAPCHAIN : IN FUNCTION \"create\" FAILED TO GET SURFACE INFO", "");
        return surface_info.result;
    }

    this->p_window         = &window;
    this->p_queue          = &queue;
    this->additional_usage = additional_usage;
    this->format           = static_cast<Format>(surface_info.format.surfaceFormat.format);

    VkImageUsageFlags2CreateInfoKHR usage_info {
        .sType = VK_STRUCTURE_TYPE_IMAGE_USAGE_FLAGS_2_CREATE_INFO_KHR,
        .usage = Vulkan::Image::Usage::ColorAttachment | additional_usage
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

    if (result.is_invalid()) {
        logger.warning("SWAPCHAIN : FAILED TO CREATE SWAPCHAIN", "ERROR: {}", result.get_name());
        this->reset_items();
        return result;
    }

    u32 images_count;
    vkGetSwapchainImagesKHR(this->get_device(), this->handle, &images_count, nullptr);

    this->views.resize(images_count);

    result = this->get_images();

    if (result.is_invalid()) {
        this->reset_items();
        return result;
    }

    this->command_buffers.create(queue);
    this->image_semaphores.create(this->get_device());
    this->queue_fences.create(this->get_device());
    this->present_semaphores.create(this->get_device(), this->views.size());

    return Error::Success;
}

Vulkan::Swapchain::~Swapchain() {
    if (this->is_valid()) vkDestroySwapchainKHR(this->get_device(), this->handle, nullptr);
    else logger.warning("SWAPCHAIN : NON-VALID OBJECT CALLED DESTRUCTOR", "");

    this->reset_items();
}

Vulkan::Swapchain::ViewInfo Vulkan::Swapchain::get_view(Semaphore semaphore, u64 timeout) {
    if (this->is_invalid()) {
        logger.warning("SWAPCHAIN : FUNCTION \"get_image\" WAS CALLED BY INVALID SWAPCHAIN", "");
        return { .result = Error::InvalidSwapchain };
    }

    u32 image_index;
    Result result = vkAcquireNextImageKHR(this->get_device(), this->handle, timeout, semaphore, nullptr, &image_index);

    if (result.is_invalid()) {
        if (result != Error::OutOfDateKHR) logger.warning("SWAPHAIN : IN FUNCTION \"get_image\" FAILED TO GET READY IMAGE", "ERROR: {}", result.get_name());
        return { .result = result };
    }

    return { .result = Error::Success, .p_handle = &this->views[image_index], .id = image_index };
}

Vulkan::Result Vulkan::Swapchain::get_images() {
    auto images = GetElements::function<GetElements::Usage::WithCheck, VkImage>(vkGetSwapchainImagesKHR, this->get_device(), this->handle);

    if (images.result.is_invalid()) {
        logger.warning("SWAPCHAIN : IN FUNCTION \"get_images\" FAILED TO GET SWAPCHAIN IMAGES", "");
        return images.result;
    }

    for (u64 i = 0; i < images.elements.size(); ++i) {
        this->views[i].reset_items();
        this->views[i].set(images.elements[i], 1, this->format, this->get_window().get_extent(), this->additional_usage | Image::Usage::ColorAttachment, 0, 1, Image::View::Aspect::Color);
    }

    return Error::Success;
}

Vulkan::Result Vulkan::Swapchain::present_image() {
    if (this->queue_fences[this->current_frame].is_signaled() == Error::NotReady) return Error::NotReady;

    auto view_info = this->get_view(this->image_semaphores[this->current_frame]);

    if (view_info.result.is_invalid()) {
        logger.warning("SWAPCHAIN : IN FUNCTION \"present_image\" FAILED TO GET IMAGE VIEW", "");
        return view_info.result;
    }

    if (this->record_callback == nullptr) logger.warning("SWAPCHAIN : RECORD CALLBACK WASN'T SETTED", "");

    this->command_buffers[this->current_frame].begin();

    this->record_callback(this->command_buffers[this->current_frame], *view_info.p_handle, view_info.id);

    this->command_buffers[this->current_frame].end();

    VkSemaphoreSubmitInfo image_semaphore_info {
        .sType     = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
        .semaphore = this->image_semaphores[this->current_frame]
    };

    VkSemaphoreSubmitInfo present_semaphore_info {
        .sType     = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
        .semaphore = this->present_semaphores[view_info.id]
    };

    VkCommandBufferSubmitInfo command_buffer_info {
        .sType         = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
        .commandBuffer = this->command_buffers[this->current_frame]
    };

    this->get_queue().submit({
        VkSubmitInfo2 {
            .sType                    = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .waitSemaphoreInfoCount   = 1,
            .pWaitSemaphoreInfos      = &image_semaphore_info,
            .commandBufferInfoCount   = 1,
            .pCommandBufferInfos      = &command_buffer_info,
            .signalSemaphoreInfoCount = 1,
            .pSignalSemaphoreInfos    = &present_semaphore_info
        }
    }, this->queue_fences[this->current_frame]);

    VkPresentInfoKHR present_info {
        .sType              = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores    = present_semaphores[view_info.id].get_data(),
        .swapchainCount     = 1,
        .pSwapchains        = &handle,
        .pImageIndices      = &view_info.id
    };

    Result result = vkQueuePresentKHR(this->get_queue(), &present_info);

    this->current_frame = (current_frame + 1) % FramesInFlight;

    if (result.is_invalid()) {
        logger.warning("SWAPCHAIN : FAILED TO PRESENT IMAGE", "ERROR: {}", result.get_name());
        return result;
    }

    return Error::Success;
}

void Vulkan::Swapchain::set_record_callback(RecordCallback callback) {
    this->record_callback = callback;
}