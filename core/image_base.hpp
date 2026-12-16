struct ImageBase {
    VkImage image = nullptr;

    VkImageSubresourceRange subresource_range = {};

    VkImageLayout         layout = VK_IMAGE_LAYOUT_UNDEFINED,              l_layout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkAccessFlags2        access = VK_ACCESS_2_NONE,                       l_access = VK_ACCESS_2_NONE;
    VkPipelineStageFlags2 stage  = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT, l_stage = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;

    constexpr ImageBase() {}

    constexpr ImageBase(ImageBase&&)        noexcept;
    constexpr void operator = (ImageBase&&) noexcept;

    constexpr void swap_items();
    constexpr void reset_items();
    constexpr void set_items(VkImageLayout, VkAccessFlags2, VkPipelineStageFlags2);

    Result cmd_copy(CommandBuffer, const ImageBase&, const std::vector<VkImageCopy>&);
    Result cmd_clear(CommandBuffer, VkClearColorValue);

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->image == nullptr; }
};

constexpr ImageBase::ImageBase(ImageBase&& image) noexcept {
    this->image             = image.image;
    this->subresource_range = image.subresource_range;
    this->layout            = image.layout;
    this->l_layout          = image.l_layout;
    this->access            = image.access;
    this->l_access          = image.l_access;
    this->stage             = image.stage;
    this->l_stage           = image.l_stage;

    image.image             = nullptr;
    image.subresource_range = {};
    image.layout            = VK_IMAGE_LAYOUT_UNDEFINED;
    image.l_layout          = VK_IMAGE_LAYOUT_UNDEFINED;
    image.access            = VK_ACCESS_2_NONE;
    image.l_access          = VK_ACCESS_2_NONE;
    image.stage             = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
    image.l_stage           = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
}

constexpr void ImageBase::operator = (ImageBase&& image) noexcept {
    this->image             = image.image;
    this->subresource_range = image.subresource_range;
    this->layout            = image.layout;
    this->l_layout          = image.l_layout;
    this->access            = image.access;
    this->l_access          = image.l_access;
    this->stage             = image.stage;
    this->l_stage           = image.l_stage;

    image.image             = nullptr;
    image.subresource_range = {};
    image.layout            = VK_IMAGE_LAYOUT_UNDEFINED;
    image.l_layout          = VK_IMAGE_LAYOUT_UNDEFINED;
    image.access            = VK_ACCESS_2_NONE;
    image.l_access          = VK_ACCESS_2_NONE;
    image.stage             = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
    image.l_stage           = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
}

constexpr void ImageBase::swap_items() {
    VkImageLayout m_layout = this->layout;
    this->layout   = this->l_layout;
    this->l_layout = m_layout;

    VkAccessFlags2 m_access = this->access;
    this->access   = this->l_access;
    this->l_access = m_access;

    VkPipelineStageFlags2 m_stage = this->stage;
    this->stage   = this->l_stage;
    this->l_stage = m_stage;
}

constexpr void ImageBase::reset_items() {
    this->swap_items();

    this->subresource_range = {};

    this->layout = VK_IMAGE_LAYOUT_UNDEFINED;
    this->access = VK_ACCESS_2_NONE;
    this->stage  = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
}

constexpr void ImageBase::set_items(VkImageLayout layout, VkAccessFlags2 access, VkPipelineStageFlags2 stage) {
    this->swap_items();

    this->layout = layout;
    this->access = access;
    this->stage  = stage;
}

Result ImageBase::cmd_copy(CommandBuffer command_buffer, const ImageBase& image, const std::vector<VkImageCopy>& copy_regions) {
    if constexpr (!unsafe_check) if (command_buffer.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("IMAGE-BASE", "TO FUNCTION \"cmd_copy\" PASSED INVALID COMMAND BUFFER");
        return Error::InvalidCommandBuffer;
    }

    vkCmdCopyImage(command_buffer, image.image, image.layout, this->image, this->layout, static_cast<u32>(copy_regions.size()), copy_regions.data());

    return Error::Success;
}

Result ImageBase::cmd_clear(CommandBuffer command_buffer, VkClearColorValue clear_color) {
    if constexpr (!unsafe_check) if (command_buffer.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("IMAGE-BASE", "TO FUNCTION \"cmd_copy\" PASSED INVALID COMMAND BUFFER");
        return Error::InvalidCommandBuffer;
    }

    vkCmdClearColorImage(command_buffer, this->image, this->layout, &clear_color, 1, &this->subresource_range);

    return Error::Success;
}