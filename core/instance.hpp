struct Instance {
    VkInstance instance = nullptr;

    PFN_vkGetPhysicalDeviceDescriptorSizeEXT vkGetPhysicalDeviceDescriptorSizeEXT;
    PFN_vkWriteResourceDescriptorsEXT        vkWriteResourceDescriptorsEXT;
    PFN_vkCreateShadersEXT                   vkCreateShadersEXT;
    PFN_vkDestroyShaderEXT                   vkDestroyShaderEXT;
    PFN_vkCmdBindShadersEXT                  vkCmdBindShadersEXT;
    PFN_vkCmdBindResourceHeapEXT             vkCmdBindResourceHeapEXT;

    Result create();

    constexpr Instance() {}

    Instance(const Instance&) = delete;
    Instance(Instance&&)      = delete;

    Instance& operator = (const Instance&) = delete;
    Instance& operator = (Instance&&)      = delete;

    ~Instance();

    constexpr operator VkInstance() { return this->instance; }

    constexpr bool is_valid()   { return !this->is_invalid(); }
    constexpr bool is_invalid() { return this->instance == nullptr; }
};

Result Instance::create() {
    VkApplicationInfo application_info {
        .sType      = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .apiVersion = VK_API_VERSION_1_4
    };

    std::vector<const char*> validation_layers {
        "VK_LAYER_KHRONOS_validation"
    };

    std::vector<const char*> extensions {
        VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME
    };

#ifdef VULKAN_HPP_USING_GRAPHICS
    u32 glfw_extensions_count;
    const char** glfw_extensions = glfwGetRequiredInstanceExtensions(&glfw_extensions_count);

    extensions.insert(extensions.end(), glfw_extensions, glfw_extensions + glfw_extensions_count);
#endif

    VkInstanceCreateInfo create_info {
        .sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo        = &application_info,
        .enabledLayerCount       = static_cast<u32>(validation_layers.size()),
        .ppEnabledLayerNames     = validation_layers.data(),
        .enabledExtensionCount   = static_cast<u32>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    Result result = vkCreateInstance(&create_info, nullptr, &this->instance);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("INSTANCE", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
        return result;
    }

    this->vkGetPhysicalDeviceDescriptorSizeEXT = reinterpret_cast<PFN_vkGetPhysicalDeviceDescriptorSizeEXT>(vkGetInstanceProcAddr(this->instance, "vkGetPhysicalDeviceDescriptorSizeEXT"));
    this->vkWriteResourceDescriptorsEXT        = reinterpret_cast<PFN_vkWriteResourceDescriptorsEXT>(vkGetInstanceProcAddr(this->instance, "vkWriteResourceDescriptorsEXT"));
    this->vkCreateShadersEXT                   = reinterpret_cast<PFN_vkCreateShadersEXT>(vkGetInstanceProcAddr(this->instance, "vkCreateShadersEXT"));
    this->vkDestroyShaderEXT                   = reinterpret_cast<PFN_vkDestroyShaderEXT>(vkGetInstanceProcAddr(this->instance, "vkDestroyShaderEXT"));
    this->vkCmdBindShadersEXT                  = reinterpret_cast<PFN_vkCmdBindShadersEXT>(vkGetInstanceProcAddr(this->instance, "vkCmdBindShadersEXT"));
    this->vkCmdBindResourceHeapEXT             = reinterpret_cast<PFN_vkCmdBindResourceHeapEXT>(vkGetInstanceProcAddr(this->instance, "vkCmdBindResourceHeapEXT"));

    return Error::Success;
}

Instance::~Instance() {
    if (!this->is_invalid()) {
        vkDestroyInstance(this->instance, nullptr);

        this->instance = nullptr;

    } else if constexpr (!unsafe_log) logger.warning("INSTANCE", "NON-VALID OBJECT CALLED DESTRUCTOR");
}