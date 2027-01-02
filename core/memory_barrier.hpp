namespace Vulkan {
    struct MemoryBarrier {
        std::vector<VkMemoryBarrier2>       global_memory_barriers;
        std::vector<VkBufferMemoryBarrier2> buffer_memory_barriers;
        std::vector<VkImageMemoryBarrier2>  image_memory_barriers;

        void add(PipelineStage::Value src_stage, Access::Value src_access, PipelineStage::Value dst_stage, Access::Value dst_access);
        Result add(Image::View&, Image::View::Layout, Access::Value, PipelineStage::Value);

        Result cmd_set(CommandBuffer&);
    };
};

Vulkan::Result Vulkan::MemoryBarrier::add(Image::View& view, Image::View::Layout new_layout, Access::Value new_access, PipelineStage::Value new_stage) {
    if (view.is_invalid()) {
        logger.warning("MEMORY BARRIER : TO FUNCTION \"add_image_translation\" PASSED INVALID IMAGE VIEW", "");
        return Error::InvalidImageView;
    }

    this->image_memory_barriers.push_back(VkImageMemoryBarrier2 {
        .sType            = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .srcStageMask     = view.stage,
        .srcAccessMask    = view.access,
        .dstStageMask     = new_stage,
        .dstAccessMask    = new_access,
        .oldLayout        = static_cast<VkImageLayout>(view.layout),
        .newLayout        = static_cast<VkImageLayout>(new_layout),
        .image            = view.get_handle(),
        .subresourceRange = view.view_info.subresourceRange
    });

    view.set_items(new_layout, new_access, new_stage);

    return Error::Success;
}

void Vulkan::MemoryBarrier::add(PipelineStage::Value src_stage, Access::Value src_access, PipelineStage::Value dst_stage, Access::Value dst_access) {
    this->global_memory_barriers.push_back(VkMemoryBarrier2 {
        .sType         = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask  = src_stage,
        .srcAccessMask = src_access,
        .dstStageMask  = dst_stage,
        .dstAccessMask = dst_access
    });
}

Vulkan::Result Vulkan::MemoryBarrier::cmd_set(CommandBuffer& command_buffer) {
    if (command_buffer.is_invalid()) {
        logger.warning("MEMORY BARRIER : TO FUNCTION \"cmd_set\" PASSED INVALID COMMAND BUFFER", "");
        return Error::InvalidCommandBuffer;
    }

    VkDependencyInfo dependency_info {
        .sType                    = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
        .memoryBarrierCount       = static_cast<u32>(this->global_memory_barriers.size()),
        .pMemoryBarriers          = this->global_memory_barriers.data(),
        .bufferMemoryBarrierCount = static_cast<u32>(this->buffer_memory_barriers.size()),
        .pBufferMemoryBarriers    = this->buffer_memory_barriers.data(),
        .imageMemoryBarrierCount  = static_cast<u32>(this->image_memory_barriers.size()),
        .pImageMemoryBarriers     = this->image_memory_barriers.data()
    };

    vkCmdPipelineBarrier2(command_buffer, &dependency_info);

    this->global_memory_barriers.clear();
    this->buffer_memory_barriers.clear();
    this->image_memory_barriers.clear();

    return Error::Success;
}
