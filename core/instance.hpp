#define Instance_LoadProcAddr(function, full_function_name) \
    if constexpr (std::is_same_v<Function, decltype(function)>) {\
        function = reinterpret_cast<decltype(function)>(vkGetInstanceProcAddr(this->handle, #full_function_name));\
        if (function == nullptr) {\
            has_error = true;\
            function_name = #function;\
        }\
    }\

template<typename Function>
Vulkan::Result Vulkan::Instance::load(Function&&) {
    bool             has_error     = false;
    std::string_view function_name = "";

         Instance_LoadProcAddr(get_descriptor_size,        vkGetPhysicalDeviceDescriptorSizeEXT)
    else Instance_LoadProcAddr(write_resource_descriptors, vkWriteResourceDescriptorsEXT)
    else Instance_LoadProcAddr(create_shaders,             vkCreateShadersEXT)
    else Instance_LoadProcAddr(destroy_shader,             vkDestroyShaderEXT)
    else Instance_LoadProcAddr(cmd_bind_shaders,           vkCmdBindShadersEXT)
    else Instance_LoadProcAddr(cmd_bind_resource_heap,     vkCmdBindResourceHeapEXT)
    else {
        has_error     = true;
        function_name = "INVALID FUNCTION NAME";
    }

    if (has_error) {
        logger.warning("INSTANCE : FAILED TO LOAD FUNCTION", "NAME: {}", function_name);
        return Error::InvalidParameter;

    } else return Error::Success;
}

#undef Instance_LoadProcAddr

Vulkan::Result Vulkan::Instance::Extensions::set_extensions() {
    auto [result, extensions] = GetElements::function<GetElements::Usage::WithCheck, VkExtensionProperties>(vkEnumerateInstanceExtensionProperties, nullptr);
    if (result.is_invalid()) return result;

    for (auto [extension, version] : extensions) this->modifications.insert(extension);

    return Error::Success;
}

Vulkan::Result Vulkan::Instance::Extensions::add_extension(const Modification& extension) {
    bool result = dynamic_cast<ModificationsObject*>(this)->add_modification("INSTANCE EXTENSION", extension);
    return result ? Error::Success : Error::ExtensionNotPresent;
}

Vulkan::Result Vulkan::Instance::Layers::set_layers() {
    auto [result, layers] = GetElements::function<GetElements::Usage::WithCheck, VkLayerProperties>(vkEnumerateInstanceLayerProperties);
    if (result.is_invalid()) return result;

    for (auto [layer, version, _, __] : layers) this->modifications.insert(layer);

    return Error::Success;
}

Vulkan::Result Vulkan::Instance::Layers::add_layer(const Modification& layer) {
    bool result = dynamic_cast<ModificationsObject*>(this)->add_modification("LAYER", layer);
    return result ? Error::Success : Error::LayerNotPresent;
}

Vulkan::Instance::Instance() {
    Result result = this->instance_extensions.set_extensions();
    if (result.is_invalid()) logger.warning("INSTANCE : FAILED TO GET INSTANCE EXTENSIONS", "ERROR: {}", result.get_name());

    result = this->instance_layers.set_layers();
    if (result.is_invalid()) logger.warning("INSTANCE : FAILED TO GET INSTANCE LAYERS", "ERROR: {}", result.get_name());

    this->extensions.set_compare_extensions(this->instance_extensions);
    this->layers.set_compare_layers(this->instance_layers);
}

Vulkan::Result Vulkan::Instance::create() {
    VkApplicationInfo application_info {
        .sType      = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .apiVersion = VK_API_VERSION_1_4
    };

    std::vector<const char*> layers;
    layers.reserve(this->layers.modifications.size());

    std::vector<const char*> extensions;

    for (auto& extension : this->extensions.modifications) extensions.push_back(extension.c_str());
    for (auto& layer     : this->layers.modifications)     layers.push_back(layer.c_str());

    VkInstanceCreateInfo create_info {
        .sType                   = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo        = &application_info,
        .enabledLayerCount       = static_cast<u32>(layers.size()),
        .ppEnabledLayerNames     = layers.data(),
        .enabledExtensionCount   = static_cast<u32>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    Result result = vkCreateInstance(&create_info, nullptr, &this->handle);

    this->extensions.reset();
    this->layers.reset();

    if (result.is_invalid()) {
        logger.warning("INSTANCE : FAILED TO CREATE", "ERROR: {}", result.get_name());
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
