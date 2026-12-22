struct GLFW_Library {
    Vulkan::Result initialize();
    ~GLFW_Library();
};

Vulkan::Result GLFW_Library::initialize() {
    int result = glfwInit();

    if (!result) {
        logger.warning("WINDOW", "FAILED TO INIT GLFW");
        return Vulkan::Error::GlfwInitializationFailed;
    }

    return Vulkan::Error::Success;
}

GLFW_Library::~GLFW_Library() {
    glfwTerminate();
}