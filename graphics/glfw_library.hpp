struct GLFW_Library {
    Result initialize();
    ~GLFW_Library();
};

Result GLFW_Library::initialize() {
    int result = glfwInit();

    if constexpr (!unsafe_check) if (!result) {
        if constexpr (!unsafe_log) logger.warning("WINDOW", "FAILED TO INIT GLFW");
        return Error::GlfwInitializationFailed;
    }

    return Error::Success;
}

GLFW_Library::~GLFW_Library() {
    glfwTerminate();
}