struct Image : public ImageBase {
    struct Usage {
        using Value = VkImageUsageFlags2KHR;
        enum Type : Value {
            ColorAttachment = VK_IMAGE_USAGE_2_COLOR_ATTACHMENT_BIT_KHR,
            Storage         = VK_IMAGE_USAGE_2_STORAGE_BIT_KHR,
            Sampled         = VK_IMAGE_USAGE_2_SAMPLED_BIT_KHR,
            TransferSrc     = VK_IMAGE_USAGE_2_TRANSFER_SRC_BIT_KHR,
            TransferDst     = VK_IMAGE_USAGE_2_TRANSFER_DST_BIT_KHR
        };
    };

    enum class Layout {
        Undefined   = VK_IMAGE_LAYOUT_UNDEFINED,
        General     = VK_IMAGE_LAYOUT_GENERAL,
        TransferSrc = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        TransferDst = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
    };

    VkImageDescriptorInfoEXT info;
    VkImageViewCreateInfo    view_info;
    VkExtent3D               extent;

    Usage::Value             usage;

    Device*                  p_device   = nullptr;
    VmaAllocation            allocation = nullptr;

    Result create(Device&, VkExtent3D, Usage::Value, VkFormat, VkImageAspectFlags);
    Result create(Device&, VkExtent2D, u32 depth, Usage::Value, VkFormat, VkImageAspectFlags);

    constexpr void set_info(Device&, VkExtent3D, Usage::Value, VkFormat);
    constexpr void set_info(Device&, VkExtent2D, u32 depth, Usage::Value, VkFormat);

    Image() {}
    ~Image();

    constexpr Image(Image&&)            noexcept;
    constexpr void operator = (Image&&) noexcept;

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->image == nullptr || this->allocation == nullptr; }

    constexpr Device& get_device() { return *this->p_device; }

    constexpr void reset_items();
};

constexpr Image::Image(Image&& image) noexcept : ImageBase(std::move(image)) {
    this->info       = image.info;
    this->view_info  = image.view_info;
    this->extent     = image.extent;
    this->usage      = image.usage;
    this->p_device   = image.p_device;
    this->allocation = image.allocation;

    image.reset_items();
}

constexpr void Image::operator = (Image&& image) noexcept {
    dynamic_cast<ImageBase*>(this)->operator = (std::move(image));

    this->info       = image.info;
    this->view_info  = image.view_info;
    this->extent     = image.extent;
    this->usage      = image.usage;
    this->p_device   = image.p_device;
    this->allocation = image.allocation;

    image.reset_items();
}

constexpr void Image::reset_items() {
    this->info       = {};
    this->view_info  = {};
    this->extent     = {};
    this->usage      = {};
    this->p_device   = nullptr;
    this->allocation = nullptr;
}

Image::~Image() {
    if (this->allocation != nullptr) {
        vmaDestroyImage(this->p_device->allocator, this->image, this->allocation);

        this->reset_items();

    } else if constexpr (!unsafe_log) if (this->image == nullptr) logger.warning("Image", "NON-VALID OBJECT CALLED DESTRUCTOR");
}

Result Image::create(Device& device, VkExtent2D extent, u32 depth, Usage::Value usage, VkFormat format, VkImageAspectFlags aspect) {
    return this->create(device, {extent.width, extent.height, depth}, usage, format, aspect);
}

Result Image::create(Device& device, VkExtent3D extent, Usage::Value usage, VkFormat format, VkImageAspectFlags aspect) {
    if constexpr (!unsafe_check) if (device.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("IMAGE", "TO FUNCTION \"create\" PASSED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    this->extent   = extent;

    this->p_device = &device;

    this->subresource_range = {
        .aspectMask     = aspect,
        .baseMipLevel   = 0,
        .levelCount     = 1,
        .baseArrayLayer = 0,
        .layerCount     = 1
    };

    this->usage = usage;

    this->view_info = {
        .sType            = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image            = this->image,
        .viewType         = VK_IMAGE_VIEW_TYPE_2D,
        .format           = format,
        .subresourceRange = this->subresource_range
    };

    this->info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT,
        .pView = &this->view_info
    };

    VkImageUsageFlags2CreateInfoKHR usage_info {
        .sType = VK_STRUCTURE_TYPE_IMAGE_USAGE_FLAGS_2_CREATE_INFO_KHR,
        .usage = usage
    };

    VkImageCreateInfo create_info {
        .sType         = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .pNext         = &usage_info,
        .imageType     = VK_IMAGE_TYPE_2D,
        .format        = format,
        .extent        = this->extent,
        .mipLevels     = 1,
        .arrayLayers   = 1,
        .samples       = VK_SAMPLE_COUNT_1_BIT,
        .tiling        = VK_IMAGE_TILING_OPTIMAL,
        .sharingMode   = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };

    VmaAllocationCreateInfo allocation_info {
        .usage = VMA_MEMORY_USAGE_GPU_ONLY
    };

    Result result = vmaCreateImage(device.allocator, &create_info, &allocation_info, &this->image, &this->allocation, nullptr);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("IMAGE", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
        this->reset_items();
    }

    return result;
}

constexpr void Image::set_info(Device& device, VkExtent2D extent, u32 depth, Usage::Value usage, VkFormat format) {
    this->set_info(device, {extent.width, extent.height, depth}, usage, format);
}

constexpr void Image::set_info(Device& device, VkExtent3D extent, Usage::Value usage, VkFormat format) {
    this->extent = extent;
    this->usage = usage;
    this->view_info = {
        .sType            = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image            = this->image,
        .viewType         = VK_IMAGE_VIEW_TYPE_2D,
        .format           = format,
        .subresourceRange = this->subresource_range
    };
    this->info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT,
        .pView = &this->view_info
    };
    this->p_device = &device;
}