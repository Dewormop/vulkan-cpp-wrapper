#include "vulkan.hpp"
#include "graphics/vulkan.hpp"

using namespace Vulkan;

int main() {
    GLFW_Library glfw_library;

    glfw_library.initialize();

    Instance       instance;
    PhysicalDevice physical_device;
    Device         device;

    Vulkan::u32 extension_count;
    const char** extensions = glfwGetRequiredInstanceExtensions(&extension_count);
    for (int i = 0; i < extension_count; ++i) instance.extensions.add_extension(extensions[i]);

    instance.create();

    physical_device.get(instance);
    device.set_physical_device(physical_device);

    Queue q;
    device.add_queue(q, Queue::Usage::Compute);

    device.extensions.add_extension(VK_KHR_SWAPCHAIN_EXTENSION_NAME);

    device.create(instance);

    Window    window;
    Swapchain swapchain;

    window.create(device, "S", 1000, 500);
    swapchain.create(window);

    while (window.is_alive()) {
        window.proceed_keys();
        Vulkan::Window::poll();
    }
}
