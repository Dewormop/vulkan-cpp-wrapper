#include "vulkan.hpp"
#include "graphics/vulkan.hpp"

using namespace Vulkan;

int main() {
    GLFW_Library glfw;

    glfw.initialize();

    Instance       instance;
    PhysicalDevice physical_device;
    Device         device;

    instance.create();

    physical_device.get(instance);
    device.set_physical_device(physical_device);

    Queue q;
    device.add_queue(q, Queue::Usage::Compute);

    device.extensions.add_extension(VK_KHR_SWAPCHAIN_EXTENSION_NAME);

    device.create(instance);
}
