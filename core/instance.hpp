Vulkan::Result Vulkan::Instance::create() {
    VkApplicationInfo application_info {
        .sType      = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .apiVersion = VK_API_VERSION_1_4
    };

    std::vector<const char*> validation_layers {
  //      "VK_LAYER_KHRONOS_validation"
    };

    std::vector<const char*> extensions {
//        VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME
    };
    
    VkInstanceCreateInfo create_info {
        .sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo        = &application_info,
        .enabledLayerCount       = static_cast<u32>(validation_layers.size()),
        .ppEnabledLayerNames     = validation_layers.data(),
        .enabledExtensionCount   = static_cast<u32>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    Result result = vkCreateInstance(&create_info, nullptr, &this->handle);

    if (result.is_invalid()) {
        logger.warning("INSTANCE : FAILED TO CREATE", "ERROR: {}", "", result.get_name());
        return result;
    }

    return Error::Success;
}

Vulkan::Instance::~Instance() {
    if (this->is_valid()) {
        vkDestroyInstance(this->handle, nullptr);

        this->handle = nullptr;

    } else logger.warning("INSTANCE : NON-VALID OBJECT CALLED DESTRUCTOR", "");
}
