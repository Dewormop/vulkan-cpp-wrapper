namespace Vulkan {
    struct Image {
        struct View;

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

        VkImage       handle     = nullptr;
        Device*       p_device   = nullptr;
        VmaAllocation allocation = nullptr;

        u32          layers_count = 0;
        Format       format       = Format::Undefined;
        VkExtent2D   extent       = {};
        Usage::Value usage        = 0;

        Result create(Device&, VkExtent2D, u32 layers_count, Usage::Value, Format);

        Image() {}
        ~Image();

        constexpr Image(Image&&)            noexcept;
        constexpr void operator = (Image&&) noexcept;

        constexpr operator VkImage() { return this->handle; }

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr; }

        constexpr Device&   get_device()   { return *this->p_device; }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        constexpr void reset_items();
    };

    struct Image::View {
        struct Aspect {
            using Value = VkImageAspectFlags;
            enum : Value {
                Color = VK_IMAGE_ASPECT_COLOR_BIT,
                Depth = VK_IMAGE_ASPECT_DEPTH_BIT
            };
        };

        enum class Layout {
            Undefined   = VK_IMAGE_LAYOUT_UNDEFINED,
            General     = VK_IMAGE_LAYOUT_GENERAL,
            TransferSrc = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            TransferDst = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            Present     = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR
        };

        u32                   layers_count = 0;
        Image::Usage::Value   usage        = 0;
        VkExtent2D            extent       = {};
        VkImageViewCreateInfo view_info    = {};

        Layout               layout, last_layout;
        Access::Value        access, last_access;
        PipelineStage::Value stage,  last_stage;

        View() {}

        constexpr View(View&&)             noexcept;
        constexpr void operator = (View&&) noexcept;

        Result set(VkImage, u32 image_layers_count, Format, VkExtent2D, Image::Usage::Value, u32 view_layer_offset, u32 view_layers_count, Aspect::Value);
        Result set(Image&, u32 layer_offset, u32 layers_count, Aspect::Value);

        Result cmd_clear(CommandBuffer&, VkClearColorValue, const std::vector<VkImageSubresourceRange>&);

        Result cmd_copy(CommandBuffer&, Image::View&, const std::vector<VkImageCopy>&);
        Result cmd_copy(CommandBuffer&, Image::View&, VkExtent2D copy_extent, VkOffset2D src_offset, VkOffset2D dst_offset);

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->view_info.image == nullptr; }

        constexpr VkImage get_handle() { return this->view_info.image; }
        constexpr u32     get_width()  { return this->extent.width; }
        constexpr u32     get_height() { return this->extent.height; }

        constexpr VkImageSubresourceLayers get_layers(u32 layer_offset = 0, u32 layers_count = 1) { return { this->view_info.subresourceRange.aspectMask, this->view_info.subresourceRange.baseMipLevel, layer_offset, layers_count }; }
        constexpr VkImageSubresourceRange  get_range (u32 layer_offset = 0, u32 layers_count = 1) { return { this->view_info.subresourceRange.aspectMask, this->view_info.subresourceRange.baseMipLevel, this->view_info.subresourceRange.levelCount, layer_offset, layers_count }; }

        constexpr void reset_items();
        constexpr void set_items(Layout, Access::Value, PipelineStage::Value);
    };
};

constexpr Vulkan::Image::Image(Image&& image) noexcept {
    this->operator = (std::move(image));
}

constexpr void Vulkan::Image::operator = (Image&& image) noexcept {
    this->handle       = image.handle;
    this->p_device     = image.p_device;
    this->allocation   = image.allocation;
    this->layers_count = image.layers_count;

    image.reset_items();
}

constexpr void Vulkan::Image::reset_items() {
    this->handle       = nullptr;
    this->p_device     = nullptr;
    this->allocation   = nullptr;
    this->layers_count = 0;
}

Vulkan::Image::~Image() {
    if (this->is_invalid()) logger.warning("IMAGE : NON-VALID OBJECT CALLED DESTRUCTOR", "");

    if (this->allocation != nullptr) vmaDestroyImage(this->p_device->allocator, this->handle, this->allocation);

    this->reset_items();
}

Vulkan::Result Vulkan::Image::create(Device& device, VkExtent2D extent, u32 layers_count, Usage::Value usage, Format format) {
    if (device.is_invalid()) {
        logger.warning("IMAGE : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    this->p_device     = &device;
    this->layers_count = layers_count;
    this->format       = format;
    this->extent       = extent;
    this->usage        = usage;

    VkImageUsageFlags2CreateInfoKHR usage_info {
        .sType = VK_STRUCTURE_TYPE_IMAGE_USAGE_FLAGS_2_CREATE_INFO_KHR,
        .usage = this->usage
    };

    VkImageCreateInfo create_info {
        .sType         = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .pNext         = &usage_info,
        .imageType     = VK_IMAGE_TYPE_2D,
        .format        = static_cast<VkFormat>(format),
        .extent        = { extent.width, extent.height, 1 },
        .mipLevels     = 1,
        .arrayLayers   = layers_count,
        .samples       = VK_SAMPLE_COUNT_1_BIT,
        .tiling        = VK_IMAGE_TILING_OPTIMAL,
        .sharingMode   = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };

    VmaAllocationCreateInfo allocation_info {
        .usage = VMA_MEMORY_USAGE_GPU_ONLY,
    };

    Result result = vmaCreateImage(device.allocator, &create_info, &allocation_info, &this->handle, &this->allocation, nullptr);

    if (result.is_invalid()) {
        logger.warning("IMAGE : FAILED TO CREATE", "ERROR: {}", result.get_name());
        this->reset_items();
    }

    return result;
}

constexpr Vulkan::Image::View::View(View&& view) noexcept {
    this->operator = (std::move(view));
}

constexpr void Vulkan::Image::View::operator = (View&& view) noexcept {
    this->layers_count = view.layers_count;
    this->extent       = view.extent;
    this->view_info    = view.view_info;

    this->layout      = view.layout;
    this->last_layout = view.last_layout;
    this->access      = view.access;
    this->last_access = view.last_access;
    this->stage       = view.stage;
    this->last_stage  = view.last_stage;

    view.reset_items();
}

constexpr void Vulkan::Image::View::reset_items() {
    this->layers_count = 0;
    this->extent       = {};
    this->view_info    = {};
    this->layout       = Layout::Undefined;     this->last_layout = Layout::Undefined;
    this->access       = Access::None;          this->last_access = Access::None;
    this->stage        = PipelineStage::Bottom; this->last_stage  = PipelineStage::Bottom;
}

constexpr void Vulkan::Image::View::set_items(Layout layout, VkAccessFlags2 access, VkPipelineStageFlags2 stage) {
    this->last_layout = this->layout;
    this->layout      = layout;

    this->last_access = this->access;
    this->access      = access;

    this->last_stage  = this->stage;
    this->stage       = stage;
}

Vulkan::Result Vulkan::Image::View::set(VkImage image, u32 image_layers_count, Format format, VkExtent2D extent, Image::Usage::Value usage, u32 view_layer_offset, u32 view_layers_count, Aspect::Value aspect) {
    if (image == nullptr) {
        logger.warning("IMAGE RESOURCE : TO FUNCTION \"set\" PASSED INVALID IMAGE", "");
        return Error::InvalidImage;
    }

    this->layers_count = image_layers_count;
    this->extent       = extent;
    this->usage        = usage;
    this->view_info    = VkImageViewCreateInfo {
        .sType    = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image    = image,
        .viewType = layers_count == 1 ? VK_IMAGE_VIEW_TYPE_2D : VK_IMAGE_VIEW_TYPE_2D_ARRAY,
        .format   = static_cast<VkFormat>(format),
        .subresourceRange = VkImageSubresourceRange {
            .aspectMask     = aspect,
            .baseMipLevel   = 0,
            .levelCount     = 1,
            .baseArrayLayer = view_layer_offset,
            .layerCount     = view_layers_count
        }
    };

    return Error::Success;
}

Vulkan::Result Vulkan::Image::View::set(Image& image, u32 layer_offset, u32 layers_count, Aspect::Value aspect) {
    return this->set(image.handle, image.layers_count, image.format, image.extent, image.usage, layer_offset, layers_count, aspect);
}

Vulkan::Result Vulkan::Image::View::cmd_clear(CommandBuffer& command_buffer, VkClearColorValue clear_color, const std::vector<VkImageSubresourceRange>& clear_regions) {
    if (command_buffer.is_invalid()) {
        logger.warning("IMAGE-RESOURCE : TO FUNCTION \"cmd_copy\" PASSED INVALID COMMAND BUFFER", "");
        return Error::InvalidCommandBuffer;
    }

    vkCmdClearColorImage(command_buffer, this->get_handle(), static_cast<VkImageLayout>(this->layout), &clear_color, static_cast<u32>(clear_regions.size()), clear_regions.data());

    return Error::Success;
}

Vulkan::Result Vulkan::Image::View::cmd_copy(CommandBuffer& command_buffer, View& view, VkExtent2D copy_extent, VkOffset2D src_offset, VkOffset2D dst_offset) {
    if (command_buffer.is_invalid()) {
        logger.warning("IMAGE-RESOURCE : TO FUNCTION \"cmd_copy\" PASSED INVALID COMMAND BUFFER", "");
        return Error::InvalidCommandBuffer;
    }

    VkImageCopy copy_region {
        .srcSubresource = view.get_layers(),
        .srcOffset      = { src_offset.x, src_offset.y, 0 },
        .dstSubresource = this->get_layers(),
        .dstOffset      = { dst_offset.x, dst_offset.y, 0 },
        .extent         = { copy_extent.width, copy_extent.height, 0 }
    };

    vkCmdCopyImage(command_buffer, view.get_handle(), static_cast<VkImageLayout>(view.layout), this->get_handle(), static_cast<VkImageLayout>(this->layout), 1, &copy_region);

    return Error::Success;
}

Vulkan::Result Vulkan::Image::View::cmd_copy(CommandBuffer& command_buffer, View& view, const std::vector<VkImageCopy>& copy_regions) {
    if (command_buffer.is_invalid()) {
        logger.warning("IMAGE-RESOURCE : TO FUNCTION \"cmd_copy\" PASSED INVALID COMMAND BUFFER", "");
        return Error::InvalidCommandBuffer;
    }

    vkCmdCopyImage(command_buffer, view.get_handle(), static_cast<VkImageLayout>(view.layout), this->get_handle(), static_cast<VkImageLayout>(this->layout), static_cast<u32>(copy_regions.size()), copy_regions.data());

    return Error::Success;
}