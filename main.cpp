#include "vulkan.hpp"

using namespace Vulkan;

int main() {
    Instance i;
    i.create();

    PhysicalDevice p;
    p.select(i);

    Device d;

    d.set_physical_device(p);

    d.create(i);
}
