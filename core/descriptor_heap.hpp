struct Vulkan::Descriptor::ResourceHeap {
    struct Data {
        union {
            VkImageDescriptorInfoEXT       image_info;
            VkTexelBufferDescriptorInfoEXT texel_info;
            VkDeviceAddressRangeEXT        buffer_info;
            VkTensorViewCreateInfoARM      tensor_info;
        } data;
        VkDescriptorType type;
    };

    u64 element_size = 0;
    u64 count        = 0;
    u64 max_count    = 0;

    u64 heap_aligment = 0;

    u64 reserved_offset = 0;
    u64 reserved_size   = 0;

    std::byte* resources = nullptr;

    VkDeviceAddressRangeEXT range;
    Buffer                  heap;

    std::vector<Data>                  resources_data;
    std::vector<VkHostAddressRangeEXT> heap_addresses;

    Result create(Device&, u64 max_count);

    void add_back(Buffer&);
    void add_back(Image::View&);

    Result replace(Buffer&, u64 index);
    Result replace(Image::View&, u64 index);

    Result remove(u64 index);

    Result set_changes();

    Result cmd_set(CommandBuffer&);

    constexpr bool is_valid() const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->heap.is_invalid(); }

    constexpr Device&   get_device()   { return this->heap.get_device(); }
    constexpr Instance& get_instance() { return this->get_device().get_instance(); }
};

void Vulkan::Descriptor::ResourceHeap::add_back(Buffer& buffer) {
    VkDescriptorType type;

    if      (buffer.usage & Buffer::Usage::Uniform) type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    else if (buffer.usage & Buffer::Usage::Storage) type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;

    this->resources_data.push_back({
        .data = { .buffer_info = { buffer.get_device_address(), buffer.get_size() }},
        .type = type
    });

    this->heap_addresses.push_back(VkHostAddressRangeEXT {
        .address = this->resources + this->element_size * this->count++,
        .size    = this->element_size
    });
}

void Vulkan::Descriptor::ResourceHeap::add_back(Image::View& view) {
    VkDescriptorType type;

    if      (view.usage & Image::Usage::Storage) type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    else if (view.usage & Image::Usage::Sampled) type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;

    this->resources_data.push_back({
        .data = { .image_info = {
            .sType  = VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT,
            .pView  = &view.view_info,
            .layout = VK_IMAGE_LAYOUT_GENERAL
        }},
        .type = type
    });

    this->heap_addresses.push_back(VkHostAddressRangeEXT {
        .address = this->resources + this->element_size * this->count++,
        .size    = this->element_size
    });
}

Vulkan::Result Vulkan::Descriptor::ResourceHeap::replace(Buffer& buffer, u64 index) {
    if (index >= this->count) {
        logger.warning("DESCRIPTOR-HEAP : REPLACE INDEX OUT OF BOUNCE", "");
        return Error::OutOfBounce;
    }

    VkDescriptorType type;

    if      (buffer.usage & Buffer::Usage::Uniform) type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    else if (buffer.usage & Buffer::Usage::Storage) type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;

    this->resources_data.push_back({
        .data = { .buffer_info = { buffer.get_device_address(), buffer.get_size() }},
        .type = type
    });

    this->heap_addresses.push_back(VkHostAddressRangeEXT {
        .address = this->resources + this->element_size * index,
        .size    = this->element_size
    });

    return Error::Success;
}

Vulkan::Result Vulkan::Descriptor::ResourceHeap::replace(Image::View& view, u64 index) {
    if (index >= this->count) {
        logger.warning("DESCRIPTOR-HEAP : REPLACE INDEX OUT OF BOUNCE", "");
        return Error::OutOfBounce;
    }

    VkDescriptorType type;

    if      (view.usage & Image::Usage::Storage) type = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    else if (view.usage & Image::Usage::Sampled) type = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;

    this->resources_data.push_back({
        .data = { .image_info = {
            .sType  = VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT,
            .pView  = &view.view_info,
            .layout = VK_IMAGE_LAYOUT_GENERAL
        }},
        .type = type
    });

    this->heap_addresses.push_back(VkHostAddressRangeEXT {
        .address = this->resources + this->element_size * index,
        .size    = this->element_size
    });

    return Error::Success;
}

Vulkan::Result Vulkan::Descriptor::ResourceHeap::remove(u64 index) {
    if (index >= this->count) {
        logger.warning("DESCRIPTOR-RESOURCE-HEAP : REMOVE INDEX IS OUT OF BOUNCE", "");
        return Error::OutOfBounce;
    }

    std::memmove(this->resources + index * this->element_size, this->resources + (index + 1) * this->element_size, (this->count - index - 1) * this->element_size);

    count -= 1;

    return Error::Success;
}

Vulkan::Result Vulkan::Descriptor::ResourceHeap::set_changes() {
    std::vector<VkResourceDescriptorInfoEXT> info(this->resources_data.size(), VkResourceDescriptorInfoEXT {VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT});

    for (u64 i = 0; i < info.size(); ++i) {
        info[i].type = this->resources_data[i].type;

        switch (info[i].type) {
            case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:
            case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER: info[i].data = { .pAddressRange = &this->resources_data[i].data.buffer_info }; break;

            case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
            case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:
            case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE: info[i].data = { .pImage = &this->resources_data[i].data.image_info }; break;
        }
    }

    Result result = this->get_instance().write_resource_descriptors(this->get_device(), static_cast<u32>(info.size()), info.data(), this->heap_addresses.data());

    this->resources_data.clear();
    this->heap_addresses.clear();

    if (result.is_invalid()) logger.warning("DESCRIPTOR-RESOURCE-HEAP : FAILED TO WRITE RESOURCE DESCRIPTORS", "ERROR: {}", result.get_name());

    return result;
}

Vulkan::Result Vulkan::Descriptor::ResourceHeap::create(Device& device, u64 max_count) {
    if (device.is_invalid()) {
        logger.warning("DESCRIPTOR-RESOURCE-HEAP : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    this->element_size  = std::max(device.get_physical_device().descriptor_heap_properties.bufferDescriptorSize, device.get_physical_device().descriptor_heap_properties.imageDescriptorSize);
    this->max_count     = max_count;
    this->heap_aligment = device.get_physical_device().descriptor_heap_properties.resourceHeapAlignment;

    u64 heap_size = this->element_size * this->max_count + device.get_physical_device().descriptor_heap_properties.minResourceHeapReservedRange;

    u64 heap_buffer_aligment = this->heap_aligment - (heap_size % this->heap_aligment);

    heap_size += heap_buffer_aligment;

    this->reserved_offset = this->element_size * this->max_count;
    this->reserved_size   = device.get_physical_device().descriptor_heap_properties.minResourceHeapReservedRange;

    Result result = heap.create(device, heap_size, Buffer::Usage::DescriptorHeap | Buffer::Usage::ShaderDeviceAddress);

    if (result.is_invalid()) {
        logger.warning("DESCRIPTOR-RESOURCE-HEAP : FAILED TO CREATE HEAP BUFFER", "ERROR: {}", result.get_name());
        return result;
    }

    this->range.address = this->heap.get_device_address();

    if (this->range.address == 0) return Error::InvalidDeviceAddress;

    u64 heap_aligment = this->heap_aligment - this->range.address % this->heap_aligment;

    this->range.address += heap_aligment;
    this->range.size     = this->heap.get_size() - heap_aligment;

    this->resources = reinterpret_cast<std::byte*>(this->heap.get_data()) + heap_aligment;

    return Error::Success;
}

Vulkan::Result Vulkan::Descriptor::ResourceHeap::cmd_set(CommandBuffer& command_buffer) {
    if (command_buffer.is_invalid()) {
        logger.warning("DESCRIPTOR-HEAP : TO FUNCTION \"cmd_set\" PASSED INVALID COMMAND_BUFFER", "");
        return Error::InvalidCommandBuffer;
    }

    if (this->is_invalid()) {
        logger.warning("DESCRIPTOR-HEAP : FUNCTION \"cmd_set\" CALLED BY INVALID OBJECT", "");
        return Error::InvalidResourceDescriptorHeap;
    }

    if (this->get_instance().cmd_bind_resource_heap == nullptr) {
        logger.warning("DESCRIPTOR-HEAP : FUNCTION \"cmd_bind_resource_heap\" WASN'T LOADED", "");
        return Error::UnloadedFunction;
    }

    VkBindHeapInfoEXT bind_info {
        .sType               = VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT,
        .heapRange           = this->range,
        .reservedRangeOffset = this->reserved_offset,
        .reservedRangeSize   = this->reserved_size
    };

    this->get_instance().cmd_bind_resource_heap(command_buffer, &bind_info);

    return Error::Success;
}