namespace Vulkan {
    struct Swapchain;

    struct Window {
        enum class Key;
        struct Callback { 
            enum Type {
                Key,
                WrittenChar,

                MouseButton,

                CursorPosition,
                CursorEnter,

                WindowPosition,
                WindowSize,
                WindowInFocus,
                WindowClose,
            };

            using KeyFunction            = void (*) (Window*, int key, int scancode, int action, int mods);
            using WrittenCharFunction    = void (*) (Window*, u32 code);
            using MouseButtonFunction    = void (*) (Window*, int button, int action, int mods);
            using CursorPositionFunction = void (*) (Window*, double x, double y);
            using CursorEnterFunction    = void (*) (Window*, int entered);
            using WindowPositionFunction = void (*) (Window*, int xpos, int ypos);
            using WindowSizeFunction     = void (*) (Window*, int width, int height);
            using WindowInFocusFunction  = void (*) (Window*, int focused);
            using WindowCloseFunction    = void (*) (Window*);
        };

        using WindowType = GLFWwindow*;

        inline static std::map<WindowType, Window*> windows;

        WindowType handle = nullptr;
        Swapchain* p_swapchain = nullptr;

        Surface surface;

        std::map<Callback::Type, std::vector<void*>> callbacks;

        std::queue<std::pair<Key, int>> keys_info;
        std::map<Key, std::pair<std::chrono::time_point<std::chrono::steady_clock>, bool>> keys_state;

        VkExtent2D extent;
        VkExtent2D max_extent;

        Result create(Device&, std::string_view window_name, u32 width, u32 height);

        Window() {}
        ~Window();

        Window(Window&&)           noexcept;
        void operator = (Window&&) noexcept;

        operator WindowType() { return this->handle; }

        VkExtent2D get_extent() { return this->extent; }
        void       set_extent();

        bool is_alive() { return !glfwWindowShouldClose(this->handle); }
        bool get_key_state(Key, u32 milliseconds);

        template<typename CallbackPointer>
        void set_callback(Callback::Type, CallbackPointer);

        void proceed_keys();

        constexpr Device&   get_device()   { return this->surface.get_device(); }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr; }

        void reset_items();

        static void poll() { glfwPollEvents(); }
        static void key_callback(Window* window, int key, int scancode, int action, int mods);
        template<typename Function, typename... Types>
        static void set_callback_function(Callback::Type, WindowType, Types&&...);
    };
};

enum class Vulkan::Window::Key {
    A = GLFW_KEY_A,
    B = GLFW_KEY_B,
    C = GLFW_KEY_C,
    D = GLFW_KEY_D,
    F = GLFW_KEY_F,
    G = GLFW_KEY_G,
    H = GLFW_KEY_H,
    I = GLFW_KEY_I,
    J = GLFW_KEY_J,
    K = GLFW_KEY_K,
    L = GLFW_KEY_L,
    M = GLFW_KEY_M,
    N = GLFW_KEY_N,
    O = GLFW_KEY_O,
    P = GLFW_KEY_P,
    Q = GLFW_KEY_Q,
    R = GLFW_KEY_R,
    S = GLFW_KEY_S,
    T = GLFW_KEY_T,
    U = GLFW_KEY_U,
    V = GLFW_KEY_V,
    W = GLFW_KEY_W,
    X = GLFW_KEY_X,
    Y = GLFW_KEY_Y,
    Z = GLFW_KEY_Z,

    Space          = GLFW_KEY_SPACE,
    Enter          = GLFW_KEY_ENTER,
    Tab            = GLFW_KEY_TAB,
    GraveAccent    = GLFW_KEY_GRAVE_ACCENT,

    LeftControl    = GLFW_KEY_LEFT_CONTROL,
    LeftShift      = GLFW_KEY_LEFT_SHIFT,
    LeftAlt        = GLFW_KEY_LEFT_ALT,
    RightControl   = GLFW_KEY_RIGHT_CONTROL,
    RightShift     = GLFW_KEY_RIGHT_SHIFT,
    RightAlt       = GLFW_KEY_RIGHT_ALT,

    Numpad1        = GLFW_KEY_KP_1,
    Numpad2        = GLFW_KEY_KP_2,
    Numpad3        = GLFW_KEY_KP_3,
    Numpad4        = GLFW_KEY_KP_4,
    Numpad5        = GLFW_KEY_KP_5,
    Numpad6        = GLFW_KEY_KP_6,
    Numpad7        = GLFW_KEY_KP_7,
    Numpad8        = GLFW_KEY_KP_8,
    Numpad9        = GLFW_KEY_KP_9,
    NumpadPlus     = GLFW_KEY_KP_ADD,
    NumpadMinus    = GLFW_KEY_KP_SUBTRACT,
    NumpadAsterisk = GLFW_KEY_KP_MULTIPLY,
    NumpadSlash    = GLFW_KEY_KP_DIVIDE,
};

void Vulkan::Window::reset_items() {
    this->handle      = nullptr;
    this->p_swapchain = nullptr;
    this->extent      = {};
    this->max_extent  = {};

    this->callbacks.clear();
    while (!this->keys_info.empty()) this->keys_info.pop();
    this->keys_state.clear();
}

Vulkan::Window::Window(Window&& window) noexcept {
    this->handle      = window.handle;
    this->p_swapchain = window.p_swapchain;
    this->max_extent  = window.max_extent;
    this->extent      = window.extent;

    this->surface    = std::move(window.surface);
    this->callbacks  = std::move(window.callbacks);
    this->keys_info  = std::move(window.keys_info);
    this->keys_state = std::move(window.keys_state);

    window.reset_items();
}

void Vulkan::Window::operator = (Window&& window) noexcept {
    this->handle      = window.handle;
    this->p_swapchain = window.p_swapchain;
    this->max_extent  = window.max_extent;
    this->extent      = window.extent;

    this->surface    = std::move(window.surface);
    this->callbacks  = std::move(window.callbacks);
    this->keys_info  = std::move(window.keys_info);
    this->keys_state = std::move(window.keys_state);

    window.reset_items();
}

void Vulkan::Window::set_extent() {
    glfwGetWindowSize(this->handle, reinterpret_cast<int*>(&this->extent.width), reinterpret_cast<int*>(&this->extent.height));
}

Vulkan::Result Vulkan::Window::create(Device& device, std::string_view window_name, u32 width, u32 height) {
    if (device.is_invalid()) {
        logger.warning("WINDOW : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    glfwWindowHint(GLFW_VISIBLE, false);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    this->handle = glfwCreateWindow(width, height, window_name.data(), nullptr, nullptr);

    Result result = glfwCreateWindowSurface(device.get_instance(), this->handle, nullptr, &this->surface.handle);

    if (result.is_invalid()) {
        logger.warning("WINDOW : FAILED TO CREATE SURFACE", "ERROR: {}", result.get_name());
        return result;
    }

    this->set_extent();

    this->surface.p_device = &device;

    Vulkan::Window::windows[this->handle] = this;

    this->set_callback(Callback::Key, Vulkan::Window::key_callback);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();

    glfwGetMonitorWorkarea(monitor, nullptr, nullptr, reinterpret_cast<int*>(&this->max_extent.width), reinterpret_cast<int*>(&this->max_extent.height));
    glfwSetWindowPos(this->handle, (this->max_extent.width - this->extent.width) / 2, (this->max_extent.height - this->extent.height) / 2);
    glfwShowWindow(this->handle);

    return Error::Success;
}

Vulkan::Window::~Window() {
    if (!this->is_invalid()) {
        glfwDestroyWindow(this->handle);

        this->reset_items();

    } else logger.warning("WINDOW : NON-VALID OBJECT CALLED DESTRUCTOR", ""); 
}

bool Vulkan::Window::get_key_state(Key key, u32 milliseconds) {
    if (this->keys_state.find(key) == this->keys_state.end()) return false;

    if (!this->keys_state[key].second)
        return false;

    auto current_time_stamp = std::chrono::steady_clock::now();

    if ((current_time_stamp - this->keys_state[key].first) < std::chrono::milliseconds(milliseconds))
        return false;

    this->keys_state[key].first = current_time_stamp;
    return true;
}

void Vulkan::Window::proceed_keys() {
    while (!this->keys_info.empty()) {
        auto& [key, action] = this->keys_info.front();

        if (this->keys_state.find(key) == this->keys_state.end())
            this->keys_state[key].first = std::chrono::steady_clock::now();

        this->keys_state[key].second = action == GLFW_PRESS || action == GLFW_REPEAT;

        this->keys_info.pop();
    }
}

template<typename Function, typename... Types>
void Vulkan::Window::set_callback_function(Callback::Type type, WindowType handle, Types&&... args) {
    if (Vulkan::Window::windows.find(handle) != Vulkan::Window::windows.end()) {
        for (void* callback : Vulkan::Window::windows[handle]->callbacks[type]) {
            if (callback != nullptr) reinterpret_cast<Function>(callback)(Vulkan::Window::windows[handle], args...);
        }
    }
}

template<typename CallbackPointer>
void Vulkan::Window::set_callback(Callback::Type type, CallbackPointer pointer) {
    if (this->callbacks.find(type) == this->callbacks.end()) {
        switch (type) {
            case Callback::Key:            glfwSetKeyCallback(this->handle,         [] (GLFWwindow* handle, int key, int scancode, int action, int mods) { Vulkan::Window::set_callback_function<Callback::KeyFunction>(Callback::Key, handle, key, scancode, action, mods); });          break;
            case Callback::CursorPosition: glfwSetCursorPosCallback(this->handle,   [] (GLFWwindow* handle, double x, double y)                          { Vulkan::Window::set_callback_function<Callback::CursorPositionFunction>(Callback::CursorPosition, handle, x, y); });           break;
            case Callback::CursorEnter:    glfwSetCursorEnterCallback(this->handle, [] (GLFWwindow* handle, int entered)                                 { Vulkan::Window::set_callback_function<Callback::CursorEnterFunction>(Callback::CursorEnter, handle, entered); });              break;
            case Callback::WrittenChar:    glfwSetCharCallback(this->handle,        [] (GLFWwindow* handle, u32 code)                                    { Vulkan::Window::set_callback_function<Callback::WrittenCharFunction>(Callback::WrittenChar, handle, code); });                 break;
            case Callback::WindowPosition: glfwSetWindowPosCallback(this->handle,   [] (GLFWwindow* handle, int xpos, int ypos)                          { Vulkan::Window::set_callback_function<Callback::WindowPositionFunction>(Callback::WindowPosition, handle, xpos, ypos); });         break;
            case Callback::WindowSize:     glfwSetWindowSizeCallback(this->handle,  [] (GLFWwindow* handle, int width, int height)                       { Vulkan::Window::set_callback_function<Callback::WindowSizeFunction>(Callback::WindowSize, handle, width, height); });          break;
            case Callback::WindowClose:    glfwSetWindowCloseCallback(this->handle, [] (GLFWwindow* handle)                                              { Vulkan::Window::set_callback_function<Callback::WindowCloseFunction>(Callback::WindowClose, handle); });                       break;
            case Callback::MouseButton:    glfwSetMouseButtonCallback(this->handle, [] (GLFWwindow* handle, int button, int action, int mods)            { Vulkan::Window::set_callback_function<Callback::MouseButtonFunction>(Callback::MouseButton, handle, button, action, mods); }); break;
            case Callback::WindowInFocus:  glfwSetWindowFocusCallback(this->handle, [] (GLFWwindow* handle, int focused)                                 { Vulkan::Window::set_callback_function<Callback::WindowInFocusFunction>(Callback::WindowInFocus, handle, focused); });          break;
        }
    }

    this->callbacks[type].push_back(reinterpret_cast<void*>(pointer));
}

void Vulkan::Window::key_callback(Window* p_window, int key, int scancode, int action, int mods) {
    p_window->keys_info.push({ static_cast<Key>(key), action });
}