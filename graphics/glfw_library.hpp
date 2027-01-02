Vulkan::Result Vulkan::GLFW_Library::initialize() {
    int result = glfwInit();

    if (!result) {
        Vulkan::logger.warning("GLFW LIBRARY", "FAILED TO INITIALIZE");
        return Vulkan::Error::GlfwInitializationFailed;
    }

    return Vulkan::Error::Success;
}

Vulkan::Instance::Extensions Vulkan::GLFW_Library::get_requires_extensions() {
    Vulkan::u32 count;
    const char** extensions = glfwGetRequiredInstanceExtensions(&count);

    Vulkan::Instance::Extensions extensions_object;
    for (Vulkan::u32 i = 0; i < count; ++i) extensions_object.modifications.insert(extensions[i]);

    return extensions_object;
}

Vulkan::GLFW_Library::~GLFW_Library() {
    glfwTerminate();
}
