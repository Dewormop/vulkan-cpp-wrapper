struct GLFW_Library {
    Vulkan::Result initialize();
    ~GLFW_Library();
};

Vulkan::Result GLFW_Library::initialize() {
    int result = glfwInit();

    if (!result) {
        logger.warning("GLFW LIBRARY", "FAILED TO INITIALIZE");
        return Vulkan::Error::GlfwInitializationFailed;
    }

    return Vulkan::Error::Success;
}

GLFW_Library::~GLFW_Library() {
    glfwTerminate();
}
