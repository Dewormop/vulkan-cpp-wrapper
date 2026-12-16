struct MemoryBarrier {
    std::vector<VkImageMemoryBarrier2> image_memory_barriers;

    Result add_image_translation(ImageBase&, VkImageLayout, VkAccessFlags2, VkPipelineStageFlags2);

    Result cmd_set(CommandBuffer);
};

Result MemoryBarrier::add_image_translation(ImageBase& image_base, VkImageLayout new_layout, VkAccessFlags2 new_access, VkPipelineStageFlags2 new_stage) {
    if constexpr (!unsafe_check) if (image_base.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("MEMORY BARRIER", "TO FUNCTION \"add_image_translation\" PASSED INVALID IMAGE");
        return Error::InvalidDevice;
    }

    this->image_memory_barriers.push_back(VkImageMemoryBarrier2 {
        .sType            = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .srcStageMask     = image_base.stage,
        .srcAccessMask    = image_base.access,
        .dstStageMask     = new_stage,
        .dstAccessMask    = new_access,
        .oldLayout        = image_base.layout,
        .newLayout        = new_layout,
        .image            = image_base.image,
        .subresourceRange = image_base.subresource_range 
    });

    image_base.set_items(new_layout, new_access, new_stage);

    return Error::Success;
}

Result MemoryBarrier::cmd_set(CommandBuffer command_buffer) {
    if constexpr (!unsafe_check) if (command_buffer.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("MEMORY BARRIER", "TO FUNCTION \"cmd_set_barrier\" PASSED INVALID COMMAND BUFFER");
        return Error::InvalidCommandBuffer;
    }

    VkDependencyInfo dependency_info {
        .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
        .imageMemoryBarrierCount = static_cast<u32>(image_memory_barriers.size()),
        .pImageMemoryBarriers    = image_memory_barriers.data()
    };

    vkCmdPipelineBarrier2(command_buffer, &dependency_info);

    this->image_memory_barriers.clear();

    return Error::Success;
}