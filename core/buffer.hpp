namespace Vulkan {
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

        VkBuffer      handle     = nullptr;
        u64           size       = 0;
        VmaAllocation allocation = nullptr;
        Device*       p_device   = nullptr;
        void*         p_data     = nullptr;
        Usage::Value  usage      = 0;

        Result create(Device& device, VkDeviceSize size, Usage::Value usage);

        constexpr Buffer() {}
        ~Buffer();

        constexpr Buffer(Buffer&&)           noexcept;
        constexpr void operator = (Buffer&&) noexcept;

        constexpr const void* get_data() const { return this->p_data; }
        constexpr void*       get_data()       { return this->p_data; }
        constexpr u64         get_size()       { return this->size; }

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr || this->allocation == nullptr; }

        constexpr Device&   get_device()   { return *this->p_device;                   }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        VkDeviceAddress get_device_address();

        constexpr void reset_items();
    };
};

constexpr void Vulkan::Buffer::reset_items() {
    this->handle     = nullptr;
    this->size       = 0;
    this->allocation = nullptr;
    this->p_device   = nullptr;
    this->p_data     = nullptr;
    this->usage      = 0;
}

Vulkan::Buffer::~Buffer() {
    if (this->is_valid()) {
        vmaUnmapMemory(this->p_device->allocator, this->allocation);
        vmaDestroyBuffer(this->p_device->allocator, this->handle, this->allocation);

        this->reset_items();

    } else logger.warning("BUFFER : NON-VALID OBJECT CALLED DESTRUCTOR", "");
}

constexpr Vulkan::Buffer::Buffer(Buffer&& buffer) noexcept {
    this->operator = (std::move(buffer));
}

constexpr void Vulkan::Buffer::operator = (Buffer&& buffer) noexcept {
    this->handle     = buffer.handle;
    this->size       = buffer.size;
    this->allocation = buffer.allocation;
    this->p_device   = buffer.p_device;
    this->p_data     = buffer.p_data;
    this->usage      = buffer.usage;

    buffer.reset_items();
}

Vulkan::Result Vulkan::Buffer::create(Device& device, VkDeviceSize size, Usage::Value usage) {
    if (device.is_invalid()) {
        logger.warning("BUFFER : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    if (size == 0) {
        logger.warning("BUFFER : TO FUNCTION \"create\" PASSED SIZE 0", "");
        return Error::InvalidParameter;
    }

    this->p_device = &device;
    this->size     = size;
    this->usage    = usage;

    VkBufferUsageFlags2CreateInfo usage_info {
        .sType = VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO,
        .usage = this->usage
    };

    VkBufferCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .pNext = &usage_info,
        .size  = this->size
    };

    VmaAllocationCreateInfo allocation_create_info {
        .flags         = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .requiredFlags = VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,
    };

    Result result = vmaCreateBuffer(device.allocator, &create_info, &allocation_create_info, &this->handle, &this->allocation, nullptr);

    if (result.is_invalid()) {
        logger.warning("BUFFER : FAILED TO CREATE", "ERROR: {}", result.get_name());
        this->reset_items();
        return result;
    }

    result = vmaMapMemory(device.allocator, this->allocation, &this->p_data);

    if (result.is_invalid()) {
        logger.warning("BUFFER : IN FUNCTION \"create\" FAILED TO MAP MEMORY", "ERROR: {}", result.get_name());
        this->~Buffer();
    }

    return result;
}

VkDeviceAddress Vulkan::Buffer::get_device_address() {
    if (this->is_invalid()) {
        logger.warning("BUFFER : FUNCTION \"get_device_address\" WAS USED BY INVALID BUFFER", "");
        return 0;
    }

    VkBufferDeviceAddressInfo buffer_info {
        .sType  = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
        .buffer = this->handle
    };

    VkDeviceAddress address = vkGetBufferDeviceAddress(this->get_device(), &buffer_info);

    if (address == 0) logger.warning("BUFFER : FAILED TO GET BUFFER DEVICE ADDRESS", "");

    return address;
}