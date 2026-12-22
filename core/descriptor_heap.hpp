struct Vulkan::Descriptor::Heap {
    struct Resource {
        VkSpirvResourceTypeFlagsEXT spirv_type;
        u32                         elements_count;
    };

    std::vector<VkResourceDescriptorInfoEXT> resources_info;
    std::vector<Resource>                    resources_additional_info;

    Buffer heap_buffer;

    u64 reserved_range  = 0;
    u64 align_offset    = 0;
    u64 descriptor_size = 0;

    Result create(Device&);

    Heap() {}
    ~Heap();

    constexpr Heap(Heap&&)             noexcept;
    constexpr void operator = (Heap&&) noexcept;

    constexpr void add_resource(const std::vector<Buffer>& buffers);
    constexpr void add_resource(const Buffer& buffer);
    constexpr void add_resource(std::vector<Image>& images, Image::Layout = Image::Layout::General);
    constexpr void add_resource(Image& image, Image::Layout = Image::Layout::General);

    constexpr bool is_valid()   const { return this->heap_buffer.is_valid();   }
    constexpr bool is_invalid() const { return this->heap_buffer.is_invalid(); }

    constexpr Device&    get_device()  { return this->heap_buffer.get_device(); }
    constexpr Instance& get_instance() { return this->heap_buffer.get_instance(); }

    constexpr void reset_items();

    inline Result cmd_bind(CommandBuffer);
};

constexpr void Vulkan::Descriptor::Heap::reset_items() {
    this->reserved_range  = 0;
    this->align_offset    = 0;
    this->descriptor_size = 0;
}

Vulkan::Descriptor::Heap::~Heap() {
    this->reset_items();
}

constexpr Vulkan::Descriptor::Heap::Heap(Heap&& descriptor) noexcept {
    this->operator = (std::move(descriptor));
}

constexpr void Vulkan::Descriptor::Heap::operator = (Heap&& descriptor) noexcept {
    this->resources_info            = std::move(descriptor.resources_info);
    this->resources_additional_info = std::move(descriptor.resources_additional_info);
    this->heap_buffer               = std::move(descriptor.heap_buffer);
    this->reserved_range            = descriptor.reserved_range;
    this->align_offset              = descriptor.align_offset;
    this->descriptor_size           = descriptor.descriptor_size;

    descriptor.reset_items();
}

constexpr void Vulkan::Descriptor::Heap::add_resource(const std::vector<Buffer>& buffers) {
    VkDescriptorType            resource_type       = {};
    VkSpirvResourceTypeFlagsEXT resource_spirv_type = {};

    for (u64 i = 0; i < buffers.size(); ++i) {
        if      (buffers[i].usage & Buffer::Usage::Uniform) {
            resource_type       = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT;
        }
        else if (buffers[i].usage & Buffer::Usage::Storage) {
            resource_type       = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
            resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT;
        }

        this->resources_info.push_back(VkResourceDescriptorInfoEXT {
            .sType = VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT,
            .type  = resource_type,
            .data  = VkResourceDescriptorDataEXT {
                .pAddressRange = &buffers[i].address_range
            }
        });
    }

    this->resources_additional_info.push_back(Resource {
        .spirv_type     = resource_spirv_type,
        .elements_count = static_cast<u32>(buffers.size()),
    });
}

constexpr void Vulkan::Descriptor::Heap::add_resource(const Buffer& buffer) {
    VkDescriptorType            resource_type       = {};
    VkSpirvResourceTypeFlagsEXT resource_spirv_type = {};

    if      (buffer.usage & Buffer::Usage::Uniform) {
        resource_type       = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT;
    }
    else if (buffer.usage & Buffer::Usage::Storage) {
        resource_type       = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT;
    }

    this->resources_info.push_back(VkResourceDescriptorInfoEXT {
        .sType = VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT,
        .type  = resource_type,
        .data  = VkResourceDescriptorDataEXT {
            .pAddressRange = &buffer.address_range
        }
    });

    this->resources_additional_info.push_back(Resource {
        .spirv_type     = resource_spirv_type,
        .elements_count = 1
    });
}

constexpr void Vulkan::Descriptor::Heap::add_resource(std::vector<Image>& images, Image::Layout layout) {
    VkDescriptorType            resource_type       = {};
    VkSpirvResourceTypeFlagsEXT resource_spirv_type = {};

    for (u64 i = 0; i < images.size(); ++i) {
        if      (images[i].usage & Image::Usage::Storage) {
            resource_type       = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
            resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT;
        }
        else if (images[i].usage & Image::Usage::Sampled) {
            resource_type       = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT;
        }

        images[i].info.layout = static_cast<VkImageLayout>(layout);

        this->resources_info.push_back(VkResourceDescriptorInfoEXT {
            .sType = VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT,
            .type  = resource_type,
            .data  = VkResourceDescriptorDataEXT {
                .pImage = &images[i].info
            }
        });
    }

    this->resources_additional_info.push_back(Resource {
        .spirv_type     = resource_spirv_type,
        .elements_count = static_cast<u32>(images.size())
    });
}

constexpr void Vulkan::Descriptor::Heap::add_resource(Image& image, Image::Layout layout) {
    VkDescriptorType            resource_type       = {};
    VkSpirvResourceTypeFlagsEXT resource_spirv_type = {};

    if      (image.usage & Image::Usage::Storage) {
        resource_type       = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
        resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT;
    }
    else if (image.usage & Image::Usage::Sampled) {
        resource_type       = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
        resource_spirv_type = VK_SPIRV_RESOURCE_TYPE_SAMPLED_IMAGE_BIT_EXT;
    }

    image.info.layout = static_cast<VkImageLayout>(layout);

    this->resources_info.push_back(VkResourceDescriptorInfoEXT {
        .sType = VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT,
        .type  = resource_type,
        .data  = VkResourceDescriptorDataEXT {
            .pImage = &image.info
        }
    });

    this->resources_additional_info.push_back(Resource {
        .spirv_type     = resource_spirv_type,
        .elements_count = 1
    });
}

Vulkan::Result Vulkan::Descriptor::Heap::create(Device& device) {
    if (device.is_invalid()) {
        logger.warning("DESCRIPTOR-HEAP : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    if (this->get_instance().write_resource_descriptors == nullptr) {
        logger.warning("DESCRIPTOR-HEAP : FUNCTION \"write_resource_descriptors\" WASN'T LOADED", "");
        return Error::UnloadedFunction;
    }

    this->reserved_range  = device.get_physical_device().descriptor_heap_properties.minResourceHeapReservedRange;
    this->descriptor_size = 32;

    std::vector<VkHostAddressRangeEXT> resource_descriptors(this->resources_info.size(), VkHostAddressRangeEXT { .size = this->descriptor_size });

    Result result = this->heap_buffer.create(device, this->reserved_range + device.get_physical_device().descriptor_heap_properties.resourceHeapAlignment + this->descriptor_size * resource_descriptors.size(), Buffer::Usage::DescriptorHeap | Buffer::Usage::ShaderDeviceAddress);

    if (result.is_invalid()) {
        logger.warning("DESCRIPTOR-HEAP : FAILED TO CREATE", "ERROR: {}", result.get_name());
        this->reset_items();
        return result;
    }

    this->align_offset = this->heap_buffer.address_range.address % device.get_physical_device().descriptor_heap_properties.resourceHeapAlignment;

    this->heap_buffer.address_range.address += this->align_offset;
    this->heap_buffer.address_range.size    -= this->align_offset;

    for (u64 i = 0; i < this->resources_info.size(); ++i)
        resource_descriptors[i].address = reinterpret_cast<std::byte*>(this->heap_buffer.get_data()) + (this->align_offset + this->reserved_range + this->descriptor_size * i);

    result = this->get_instance().write_resource_descriptors(device, static_cast<u32>(this->resources_info.size()), this->resources_info.data(), resource_descriptors.data());

    if (result.is_invalid()) {
        logger.warning("DESCRIPTOR-HEAP : IN FUNCTION \"create\" FAILED TO GET RESOURCE DESCRIPTORS", "ERROR: {}", result.get_name());
        this->~Heap();
    }

    return result;
}

Vulkan::Result Vulkan::Descriptor::Heap::cmd_bind(CommandBuffer command_buffer) {
    if (command_buffer.is_invalid()) {
        logger.warning("DESCRIPTOR-HEAP : TO FUNCTION \"cmd_bind\" PASSED INVALID COMMAND BUFFER", "");
        return Error::InvalidCommandBuffer;
    }

    if (this->get_instance().cmd_bind_resource_heap == nullptr) {
        logger.warning("DESCRIPTOR-HEAP : FUNCTION \"cmd_bind_resource_heap\" WASN'T LOADED", "");
        return Error::UnloadedFunction;
    }

    VkBindHeapInfoEXT heap_info {
        .sType               = VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT,
        .heapRange           = this->heap_buffer.address_range,
        .reservedRangeOffset = 0,
        .reservedRangeSize   = this->reserved_range
    };

    this->get_instance().cmd_bind_resource_heap(command_buffer, &heap_info);

    return Error::Success;
}
