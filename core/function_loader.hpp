#define FunctionLoader_LoadDeviceProcAddr(function, full_function_name) \
    if constexpr (std::is_same_v<Function, decltype(function)>) {\
        function = reinterpret_cast<decltype(function)>(vkGetDeviceProcAddr(this->get_device(), full_function_name));\
        if (function == nullptr) {\
            has_error = true;\
            function_name = #function;\
        }\
    }\

#define FunctionLoader_LoadInstanceProcAddr(function, full_function_name) \
    if constexpr (std::is_same_v<Function, decltype(function)>) {\
        function = reinterpret_cast<decltype(function)>(vkGetInstanceProcAddr(this->get_device().get_instance(), full_function_name));\
        if (function == nullptr) {\
            has_error = true;\
            function_name = #function;\
        }\
    }\

template<typename Function>
constexpr Vulkan::Result Vulkan::FunctionLoader::load(Function function) {
    bool             has_error     = false;
    std::string_view function_name = "";

         FunctionLoader_LoadInstanceProcAddr(get_descriptor_size, PFN_vkGetPhysicalDeviceDescriptorSizeEXT)
    else FunctionLoader_LoadInstanceProcAddr(write_resource_descriptor_size, PFN_vkWriteResourceDescriptorsEXT)
    else FunctionLoader_LoadInstanceProcAddr(create_shaders, PFN_vkCreateShadersEXT)
    else FunctionLoader_LoadInstanceProcAddr(destroy_shader, PFN_vkDestroyShaderEXT)
    else FunctionLoader_LoadInstanceProcAddr(cmd_bind_shaders, PFN_vkCmdBindShadersEXT)
    else FunctionLoader_LoadInstanceProcAddr(cmd_bind_resource_heap, PFN_vkCmdBindResourceHeapEXT)
    else {
        has_error     = true;
        function_name = "INVALID FUNCTION NAME";
    }

    if (has_error) {
        logger.warning("FUNCTION LOADER : FAILED TO LOAD FUNCTION", "NAME: {}", function_name);
        return Error::InvalidParameter;

    } else return Error::Result;
}

#undef FunctionLoader_LoadDeviceProcAddr
#undef FunctionLoader_LoadInstanceProcAddr
