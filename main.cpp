#include "vulkan.hpp"

using namespace Vulkan;

int main() {
    Instance i;
    i.create();
    Device d;
    d.create(i);
}
