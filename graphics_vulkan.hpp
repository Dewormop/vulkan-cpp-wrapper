//#define GLM_ENABLE_EXPERIMENTAL

/*

    You need to define macro VULKAN_HPP_USING_GRAPHICS before core/vulkan.hpp

*/

/*
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
*/

#include <glfw3.h>

namespace Vulkan {
    struct GLFW_Library {
        Result initialize();
        ~GLFW_Library();

        Instance::Extensions get_requires_extensions();
    };
};

#include "graphics/glfw_library.hpp"

#include "graphics/surface.hpp"
#include "graphics/window.hpp"
#include "graphics/swapchain.hpp"
//#include "camera.hpp"
