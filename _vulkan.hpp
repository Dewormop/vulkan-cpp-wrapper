r#include <vulkan/vulkan.h>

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

#include "core/logger.hpp"

Logger logger;

namespace Vulkan {
    struct GetElements {
        struct Usage {
            using Value = int;
            enum : Value {
                Default               = 0,
                WithCheck             = 1,
                RequiredStructureType = 2,
            };
        };

        template<typename Element>
        struct Elements {
            Result               result;
            std::vector<Element> elements;
        };

        template<typename TargetType, typename Type, typename... Types>
        static constexpr bool is_included();

        template<Usage::Value usage, typename Element, typename Function, typename... Types>
        static Elements<Element> function(Function&&, Types&&...);

        private:
        template<u32 MaxSize, typename RequiredType, typename Type, typename... Types>
        static constexpr void get_arg(RequiredType&, const Type&, const Types&...);

        template<bool is_with_check, u32 MaxSize, u32 Offset, typename Function, typename Type, typename... Types>
        static void call_function(Result&, Function&&, Type&&, Types&&...);

        template<typename Type, typename... Types>
        static constexpr u32 get_offset();
    };
};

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
