struct Buffer {
    struct Usage {
        using Value = VkBufferUsageFlags2;
        enum : Value {
            Uniform             = VK_BUFFER_USAGE_2_UNIFORM_BUFFER_BIT,
            Storage             = VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT,
            ShaderDeviceAddress = VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT,
            DescriptorHeap      = VK_BUFFER_USAGE_2_DESCRIPTOR_HEAP_BIT_EXT,
            TransferSrc         = VK_BUFFER_USAGE_2_TRANSFER_SRC_BIT,
            TransferDst         = VK_BUFFER_USAGE_2_TRANSFER_DST_BIT,
            Indirect            = VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT
        };
    };

    VkBuffer                buffer           = nullptr;
    VkDeviceAddressRangeEXT address_range    = {};
    VmaAllocation           allocation       = nullptr;
    Device*                 p_device         = nullptr;
    void*                   p_data           = nullptr;

    Usage::Value            usage;

    Result create(Device& device, VkDeviceSize size, Usage::Value usage);

    constexpr Buffer() {}
    ~Buffer();

    constexpr Buffer(Buffer&&)           noexcept;
    constexpr void operator = (Buffer&&) noexcept;

    constexpr const void* get_data() const { return this->p_data; }
    constexpr void*       get_data()       { return this->p_data; }
    constexpr u64         get_size()       { return this->address_range.size; }

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->buffer == nullptr || this->allocation == nullptr; }

    constexpr void reset_items();
};

constexpr void Buffer::reset_items() {
    this->buffer        = nullptr;
    this->address_range = {};
    this->allocation    = nullptr;
    this->p_device      = nullptr;
    this->p_data        = nullptr;
    this->usage         = 0;
}

Buffer::~Buffer() {
    if (this->is_valid()) {
        vmaUnmapMemory(this->p_device->allocator, this->allocation);
        vmaDestroyBuffer(this->p_device->allocator, this->buffer, this->allocation);

        this->reset_items();

    } else if constexpr (!unsafe_log) logger.warning("BUFFER", "NON-VALID OBJECT CALLED DESTRUCTOR");
}

constexpr Buffer::Buffer(Buffer&& buffer) noexcept {
    this->buffer        = buffer.buffer;
    this->address_range = buffer.address_range;
    this->allocation    = buffer.allocation;
    this->p_device      = buffer.p_device;
    this->p_data        = buffer.p_data;
    this->usage         = buffer.usage;

    buffer.reset_items();
}

constexpr void Buffer::operator = (Buffer&& buffer) noexcept {
    this->buffer        = buffer.buffer;
    this->address_range = buffer.address_range;
    this->allocation    = buffer.allocation;
    this->p_device      = buffer.p_device;
    this->p_data        = buffer.p_data;
    this->usage         = buffer.usage;

    buffer.reset_items();
}

Result Buffer::create(Device& device, VkDeviceSize size, Usage::Value usage) {
    if constexpr (!unsafe_check) if (device.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("BUFFER", "TO FUNCTION \"create\" PASSED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    if constexpr (!unsafe_check) if (size == 0) {
        if constexpr (!unsafe_log) logger.warning("BUFFER", "TO FUNCTION \"create\" PASSED SIZE 0");
        return Error::InvalidParameter;
    }

    this->p_device           = &device;
    this->address_range.size = size;
    this->usage              = usage;

    VkBufferUsageFlags2CreateInfo usage_info {
        .sType = VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO,
        .usage = usage
    };

    VkBufferCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext = &usage_info,
        .size  = this->address_range.size
    };

    VmaAllocationCreateInfo allocation_create_info {
        .flags         = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .requiredFlags = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
    };

    Result result = vmaCreateBuffer(device.allocator, &create_info, &allocation_create_info, &this->buffer, &this->allocation, nullptr);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("BUFFER", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
        return result;
    }

    if (usage & Usage::ShaderDeviceAddress) {
        VkBufferDeviceAddressInfo address_info {
            .sType  = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
            .buffer = this->buffer
        };

        this->address_range.address = vkGetBufferDeviceAddress(device, &address_info);

        if constexpr (!unsafe_check) if (this->address_range.address == 0) {
            if constexpr (!unsafe_log) logger.warning("BUFFER", "IN FUNCTION \"create\" FAILED TO GET BUFFER'S ADDRESS");
            return Error::InvalidDeviceAddress;
        }
    }

    result = vmaMapMemory(device.allocator, this->allocation, &this->p_data);

    if constexpr (!unsafe_check && !unsafe_log) if (result.is_invalid())
        logger.warning("BUFFER", "IN FUNCTION \"create\" FAILED TO MAP MEMORY [ ERROR: {} ]", result.get_name());

    return result;
}