Vulkan::Result Vulkan::Queue::submit(const std::vector<VkSubmitInfo2>& submit_info) {
    Result result = vkQueueSubmit2(this->handle, static_cast<u32>(submit_info.size()), submit_info.data(), nullptr);

    if (result.is_invalid())
        logger.warning("QUEUE : FAILED TO SUBMIT INFO", "ERROR: {}", result.get_name());

    return result;
}


VkPhysicalDeviceProperties Vulkan::PhysicalDevice::get_properties() {
    VkPhysicalDeviceProperties properties;

    vkGetPhysicalDeviceProperties(this->physical_device, &properties);

    return properties;
}



constexpr Vulkan::Device& Vulkan::Queue::get_device() {
    return *this->p_device;
}



constexpr void Vulkan::Device::reset_items() {
    this->handle     = nullptr;
    this->p_instance = nullptr;
}

Vulkan::Device::~Device() {
    if (this->is_valid()) {
        vmaDestroyAllocator(this->allocator);
        vkDestroyDevice(this->handle, nullptr);

        this->reset_items();
        this->allocator = nullptr;

    } else logger.warning("DEVICE : NON-VALID OBJECT CALLED DESTRUCTOR", "");
}

Vulkan::Result Vulkan::Device::create(Instance& instance) {
    if (instance.is_invalid()) {
        logger.warning("DEVICE : TO FUNCTION \"create\" PASSED NON-VALID INSTANCE", "");
        return Error::InvalidInstance;
    }

    this->p_instance = &instance;

    {
        auto [physical_device_result, physical_devices] = GetElements::function<GetElements::Usage::WithCheck, VkPhysicalDevice>(vkEnumeratePhysicalDevices, instance);

        if (physical_device_result.is_invalid()) {
            logger.warning("DEVICE : IN FUNCTION \"create\" FAILED TO GET PHYSICAL DEVICES", "ERROR: {}", physical_device_result.get_name());
            return physical_device_result;
        }

        for (VkPhysicalDevice physical_device : physical_devices) {
            PhysicalDevice physical_device_object { physical_device };

            if (physical_device_object.get_properties().deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
                this->physical_device = physical_device_object;
                break;
            }
        }

        if (this->physical_device.is_invalid()) this->physical_device = { physical_devices.front() };
    }

    VkPhysicalDeviceProperties2 physical_device_properties {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
        .pNext = &this->physical_device.descriptor_heap_properties
    };

    vkGetPhysicalDeviceProperties2(this->physical_device.physical_device, &physical_device_properties);

    std::vector<VkDeviceQueueCreateInfo> device_queues_info;
    std::vector<int>                     queues_count;

    {
        auto [queue_result, queues_properties] = GetElements::function<GetElements::Usage::Default, VkQueueFamilyProperties>(vkGetPhysicalDeviceQueueFamilyProperties, this->physical_device);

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

    std::vector<const char*> extensions {
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
        VK_EXT_SHADER_OBJECT_EXTENSION_NAME,
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_KHR_MAINTENANCE_5_EXTENSION_NAME
    };

    VkPhysicalDeviceVulkan12Features vulkan_1_2_features {
        .sType                             = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .storageBuffer8BitAccess           = true,
        .uniformAndStorageBuffer8BitAccess = true,
        .shaderInt8                        = true,
        .bufferDeviceAddress               = true
    };

    VkPhysicalDeviceSynchronization2Features synchronization_feature {
        .sType            = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES,
        .pNext            = &vulkan_1_2_features,
        .synchronization2 = true
    };

    VkPhysicalDeviceShaderObjectFeaturesEXT shader_object_feature {
        .sType        = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT,
        .pNext        = &synchronization_feature,
        .shaderObject = true
    };

    VkPhysicalDeviceDescriptorHeapFeaturesEXT descriptor_heap_feature {
        .sType          = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT,
        .pNext          = &shader_object_feature,
        .descriptorHeap = true
    };

    VkPhysicalDeviceFeatures2 features {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &descriptor_heap_feature,
        .features = {
            .shaderFloat64 = true,
        }
    };

    VkDeviceCreateInfo create_info {
        .sType                   = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext                   = &features,
        .queueCreateInfoCount    = static_cast<u32>(device_queues_info.size()),
        .pQueueCreateInfos       = device_queues_info.data(),
        .enabledExtensionCount   = static_cast<u32>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    Result result = vkCreateDevice(this->physical_device, &create_info, nullptr, &this->handle);

    for (auto& queue_info : device_queues_info) {
        delete queue_info.pQueuePriorities;
    }

    if (result.is_invalid()) {
        logger.warning("DEVICE : FAILED TO CREATE", "ERROR: {}", result.get_name());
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
        .physicalDevice   = this->physical_device,
        .device           = this->handle,
        .pVulkanFunctions = &vulkan_functions,
        .instance         = instance,
        .vulkanApiVersion = VK_API_VERSION_1_4,
    };

    Result allocator_result = vmaCreateAllocator(&allocator_create_info, &this->allocator);

    if (allocator_result.is_invalid())
        logger.warning("DEVICE : IN FUNCTION \"create\" FAILED TO CREATE VMA ALLOCATOR", "ERROR: {}", allocator_result.get_name());

    return allocator_result;
}



Vulkan::Queue::~Queue() {
    if (this->is_valid()) {
        vkDestroyCommandPool(*this->p_device, this->command_pool, nullptr);

        this->p_device     = nullptr;
        this->handle       = nullptr;
        this->command_pool = nullptr;
        this->index        = VK_QUEUE_FLAG_BITS_MAX_ENUM;

    } else logger.warning("QUEUE : NON-VALID OBJECT CALLED DESTRUCTOR", "");
}
