#include <vulkan/vulkan.h>

#define VMA_IMPLEMENTATION
#include <vma/vk_mem_alloc.h>

#include <vector>
#include <format>
#include <array>
#include <string_view>
#include <cstring>
#include <fstream>
#include <map>
#include <queue>
#include <chrono>

#include "core/logger.hpp"
Logger logger;

#include "libraries/result_type/result_type.hpp"

enum class Error;
#include "core/error.hpp"
using Result = ResultType<Error, Error::Success, int>;

#ifdef VULKAN_HPP_USING_GRAPHICS
    #include <glfw3.h>
#endif

using u64 = unsigned long long;
using i64 = long long;
using u32 = unsigned int;
using u8  = unsigned char;

constexpr bool unsafe_log   = false;
constexpr bool unsafe_check = false;

#include "core/get_function_elements.hpp"
#include "core/instance.hpp"
#include "core/device.hpp"
#include "core/command_buffer.hpp"
#include "core/semaphore.hpp"
#include "core/fences.hpp"
#include "core/buffer.hpp"
#include "core/image_base.hpp"
#include "core/image.hpp"
#include "core/descriptor_heap.hpp"
#include "core/shader.hpp"
#include "core/memory_barrier.hpp"