Vulkan::Result Vulkan::Queue::submit(const std::vector<VkSubmitInfo2>& submit_info) {
    Result result = vkQueueSubmit2(this->handle, static_cast<u32>(submit_info.size()), submit_info.data(), nullptr);

    if (result.is_invalid()) logger.warning("QUEUE : FAILED TO SUBMIT INFO", "ERROR: {}", result.get_name());

    return result;
}

Vulkan::Result Vulkan::Queue::submit_wait(const std::vector<VkCommandBuffer>& command_buffers) {
    std::vector<VkCommandBufferSubmitInfo> command_buffers_info(command_buffers.size(), VkCommandBufferSubmitInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO });

    for (u64 i = 0; i < command_buffers.size(); ++i) command_buffers_info[i].commandBuffer = command_buffers[i];

    VkSubmitInfo2 submit_info {
        .sType                  = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
        .commandBufferInfoCount = static_cast<u32>(command_buffers_info.size()),
        .pCommandBufferInfos    = command_buffers_info.data()
    };

    Result result = vkQueueSubmit2(this->handle, 1, &submit_info, nullptr);

    if (result.is_invalid()) {
        logger.warning("QUEUE : FAILED TO SUBMIT INFO AND WAIT", "ERROR: {}", result.get_name());
        return result;
    }

    result = this->wait_completion();

    if (result.is_invalid()) logger.warning("QUEUE : FAILED TO WAIT SUBMIT INFO", "ERROR: {}", result.get_name());

    return result;
}

constexpr Vulkan::Device& Vulkan::Queue::get_device() {
    return *this->p_device;
}

constexpr Vulkan::Instance& Vulkan::Queue::get_instance() {
    return this->get_device().get_instance();
}

Vulkan::Result Vulkan::Queue::wait_completion() {
    Result result = vkQueueWaitIdle(this->handle);

    if (result.is_invalid()) logger.warning("QUEUE : FAILED TO WAIT IDLE", "");

    return result;
}


Vulkan::Result Vulkan::PhysicalDevice::Extensions::set(PhysicalDevice& physical_device) {
    auto [result, extensions] = GetElements::function<GetElements::Usage::WithCheck, VkExtensionProperties>(vkEnumerateDeviceExtensionProperties, physical_device, nullptr);
    if (result.is_invalid()) return result;

    for (auto [extension, version] : extensions) this->modifications.insert(extension);

    return Error::Success;
}

Vulkan::Result Vulkan::PhysicalDevice::get(Instance& instance) {
    auto [result, physical_devices] = GetElements::function<GetElements::Usage::WithCheck, VkPhysicalDevice>(vkEnumeratePhysicalDevices, instance);

    if (result.is_invalid()) {
        logger.warning("PHYSICAL DEVICE : FAILED TO GET DEVICES", "ERROR: {}", result.get_name());
        return result;
    }

    VkPhysicalDevice cpu_device;

    for (auto device : physical_devices) {
        PhysicalDevice device_object { device };

        if (device_object.get_properties().deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU) cpu_device = device;

        if (device_object.get_properties().deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
            this->handle = device;
            break;
        }
    }

    if (this->is_invalid()) this->handle = cpu_device;

    this->physical_device_extensions.set(*this);

    VkPhysicalDeviceProperties2 physical_device_properties {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
        .pNext = &this->descriptor_heap_properties
    };

    vkGetPhysicalDeviceProperties2(this->handle, &physical_device_properties);

    return Error::Success;
}

VkPhysicalDeviceProperties Vulkan::PhysicalDevice::get_properties() {
    VkPhysicalDeviceProperties properties;

    vkGetPhysicalDeviceProperties(this->handle, &properties);

    return properties;
}



#define Device_LoadProcAddr(function, full_function_name) \
    if constexpr (std::is_same_v<Function, decltype(function)>) {\
        function = reinterpret_cast<decltype(function)>(vkGetDeviceProcAddr(this->handle, #full_function_name));\
        if (function == nullptr) {\
            has_error = true;\
            function_name = #function;\
        }\
    }\

template<typename Function>
Vulkan::Result Vulkan::Device::load(Function&&) {
    bool             has_error     = false;
    std::string_view function_name = "";

    has_error     = true;
    function_name = "INVALID FUNCTION NAME";

    if (has_error) {
        logger.warning("DEVICE : FAILED TO LOAD FUNCTION", "NAME: {}", function_name);
        return Error::InvalidParameter;

    } else return Error::Success;
}

#undef Device_LoadProcAddr

template<typename _Feature>
void Vulkan::Device::Features::add(_Feature feature) {
    if (this->p_first_feature == nullptr) {
        this->p_last_feature = reinterpret_cast<Feature*>(::operator new(sizeof(_Feature)));
        std::memcpy(this->p_last_feature, &feature, sizeof(_Feature));

        this->p_first_feature = this->p_last_feature;

    } else {
        this->p_last_feature->p_next_feature = reinterpret_cast<Feature*>(::operator new(sizeof(_Feature)));
        this->p_last_feature = this->p_last_feature->p_next_feature;
        std::memcpy(this->p_last_feature, &feature, sizeof(_Feature));
    }
}

Vulkan::Device::Features::~Features() {
    Feature* feature = this->p_first_feature;

    while (feature != nullptr) {
        Feature* last_feature = feature;
        feature = feature->p_next_feature;
        ::operator delete(last_feature);
    }

    this->p_first_feature = nullptr;
    this->p_last_feature  = nullptr;
}

constexpr void Vulkan::Device::set(PhysicalDevice& physical_device) {
    this->p_physical_device = &physical_device;
    this->extensions.set_compare(physical_device.physical_device_extensions);
}

constexpr void Vulkan::Device::reset_items() {
    this->handle            = nullptr;
    this->allocator         = nullptr;
    this->p_instance        = nullptr;
    this->p_physical_device = nullptr;
}

Vulkan::Device::~Device() {
    if (this->allocator != nullptr) vmaDestroyAllocator(this->allocator);

    if (this->is_valid()) {
        vkDestroyDevice(this->handle, nullptr);

    } else logger.warning("DEVICE : NON-VALID OBJECT CALLED DESTRUCTOR", "");

    this->reset_items();
}

Vulkan::Result Vulkan::Device::create(Instance& instance) {
    if (instance.is_invalid()) {
        logger.warning("DEVICE : TO FUNCTION \"create\" PASSED NON-VALID INSTANCE", "");
        return Error::InvalidInstance;
    }

    if (this->p_physical_device == nullptr) {
        logger.warning("DEVICE : PHYSICAL DEVICE WASN'T SETTED", "");
        return Error::InvalidPhysicalDevice;
    }

    this->p_instance = &instance;

    std::vector<VkDeviceQueueCreateInfo> device_queues_info;
    std::vector<int>                     queues_count;

    {
        auto [queue_result, queues_properties] = GetElements::function<GetElements::Usage::Default, VkQueueFamilyProperties>(vkGetPhysicalDeviceQueueFamilyProperties, this->get_physical_device());

        if (queue_result.is_invalid()) {
            logger.warning("DEVICE : IN FUNCTION \"create\" FAILED TO GET QUEUES PROPERTIES", "ERROR: {}", queue_result.get_name());
            return queue_result;
        }

        std::vector<VkDeviceQueueCreateInfo> temp_queues_info(queues_properties.size(), VkDeviceQueueCreateInfo {
            .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO
        });

        queues_count.resize(queues_properties.size(), 0);

        for (auto& [ p_queue, mask ] : this->queues) {
            for (u64 i = 0; i < queues_properties.size(); ++i) {
                if (mask & queues_properties[i].queueFlags) {
                    p_queue->index = i;
                    temp_queues_info[i].queueCount += 1;
                    break;
                }
            }
        }

        for (u64 i = 0; i < temp_queues_info.size(); ++i) {
            if (temp_queues_info[i].queueCount != 0) {
                temp_queues_info[i].queueFamilyIndex = i;
                temp_queues_info[i].pQueuePriorities = new const float[temp_queues_info[i].queueCount](0.5);

                device_queues_info.push_back(temp_queues_info[i]);
            }
            i += 1;
        }
    }

    std::vector<const char*> extensions;
    for (const auto& extension : this->extensions.modifications) extensions.push_back(extension.c_str());

    VkDeviceCreateInfo create_info {
        .sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext                   = this->features.p_first_feature,
        .queueCreateInfoCount    = static_cast<u32>(device_queues_info.size()),
        .pQueueCreateInfos       = device_queues_info.data(),
        .enabledExtensionCount   = static_cast<u32>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    Result result = vkCreateDevice(this->get_physical_device(), &create_info, nullptr, &this->handle);

    this->features.~Features();
    this->extensions.reset();

    for (auto& queue_info : device_queues_info) {
        delete queue_info.pQueuePriorities;
    }

    if (result.is_invalid()) {
        logger.warning("DEVICE : FAILED TO CREATE", "ERROR: {}", result.get_name());
        this->reset_items();
        this->queues.clear();
        return result;
    }

    for (auto& [p_queue, _] : this->queues) {
        p_queue->p_device = this;

        vkGetDeviceQueue(this->handle, p_queue->index, queues_count[p_queue->index]++, &p_queue->handle);

        VkCommandPoolCreateInfo command_pool_create_info {
            .sType            = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
            .flags            = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
            .queueFamilyIndex = p_queue->index,
        };

        Result pool_result = vkCreateCommandPool(this->handle, &command_pool_create_info, nullptr, &p_queue->command_pool);

        if (pool_result.is_invalid()) {
            logger.warning("DEVICE : IN FUNCTION \"create\" FAILED TO CREATE COMMAND POOL", "ERROR: {}", pool_result.get_name());
            return pool_result;
        }
    }

    this->queues.clear();

    VmaVulkanFunctions vulkan_functions {
        .vkGetInstanceProcAddr = vkGetInstanceProcAddr,
        .vkGetDeviceProcAddr   = vkGetDeviceProcAddr
    };

    VmaAllocatorCreateInfo allocator_create_info {
        .flags            = VMA_ALLOCATOR_CREATE_KHR_MAINTENANCE5_BIT | VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
        .physicalDevice   = this->get_physical_device(),
        .device           = this->handle,
        .pVulkanFunctions = &vulkan_functions,
        .instance         = instance,
        .vulkanApiVersion = VK_API_VERSION_1_4,
    };

    Result allocator_result = vmaCreateAllocator(&allocator_create_info, &this->allocator);

    if (allocator_result.is_invalid()) {
        logger.warning("DEVICE : IN FUNCTION \"create\" FAILED TO CREATE VMA ALLOCATOR", "ERROR: {}", allocator_result.get_name());
        this->~Device();
    }

    return allocator_result;
}

Vulkan::Result Vulkan::Device::wait_completion() {
    Result result = vkDeviceWaitIdle(this->handle);

    if (result.is_invalid()) logger.warning("DEVICE : FAILED TO WAIT IDLE", "");

    return result;
}



Vulkan::Queue::~Queue() {
    if (this->is_valid()) {
        vkDestroyCommandPool(*this->p_device, this->command_pool, nullptr);

    } else logger.warning("QUEUE : NON-VALID OBJECT CALLED DESTRUCTOR", "");

    this->reset_items();
}

constexpr void Vulkan::Queue::reset_items() {
    this->p_device     = nullptr;
    this->handle       = nullptr;
    this->command_pool = nullptr;
    this->index        = VK_QUEUE_FLAG_BITS_MAX_ENUM;
}