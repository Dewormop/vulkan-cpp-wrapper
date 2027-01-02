#include <vulkan/vulkan.h>

#include <vector>
#include <format>
#include <array>
#include <string_view>
#include <cstring>
#include <fstream>
#include <map>
#include <queue>
#include <set>
#include <chrono>

#define VMA_IMPLEMENTATION

#include "libraries/vma/vk_mem_alloc.h"

#include "libraries/result_type/result_type.hpp"

namespace Vulkan {
    struct Logger {
        template<typename... Types>
        constexpr void info(std::string_view format_message, std::string_view parameters, Types&&... args) {
            if (!parameters.empty()) printf("%s\n", std::vformat(std::format("\033[34mINFO.\033[0m    {} [ {} ]", format_message, parameters), std::make_format_args(args...)).c_str());
            else                     printf("%s\n", std::vformat(std::format("\033[34mINFO.\033[0m    {}", format_message), std::make_format_args(args...)).c_str());
        }

        template<typename... Types>
        constexpr void warning(std::string_view format_message, std::string_view parameters, Types&&... args) {
            if (!parameters.empty()) printf("%s\n", std::vformat(std::format("\033[93mWARNING.\033[0m {} [ {} ]", format_message, parameters), std::make_format_args(args...)).c_str());
            else                     printf("%s\n", std::vformat(std::format("\033[93mWARNING.\033[0m {}", format_message), std::make_format_args(args...)).c_str());
        }

        template<typename... Types>
        constexpr void debug(std::string_view format_message, std::string_view parameters, Types&&... args) {
            if (!parameters.empty()) printf("%s\n", std::vformat(std::format("\033[90mDEBUG.\033[0m   {} [ {} ]", format_message, parameters), std::make_format_args(args...)).c_str());
            else                     printf("%s\n", std::vformat(std::format("\033[90mDEBUG.\033[0m   {}", format_message), std::make_format_args(args...)).c_str());
        }
    };

    Logger logger;

    enum class Error;

    struct Access {
        using Value = VkAccessFlags2;
        enum Type : Value;
    };

    enum class Format;

    struct PipelineStage {
        using Value = VkPipelineStageFlags2;
        enum Type : Value;
    };
};

#include "core/enums.hpp"
#include "core/errors.hpp"

namespace Vulkan {
    using u64 = unsigned long long;
    using i64 = long long;
    using u32 = unsigned int;
    using u8  = unsigned char;

    using Result = ResultType<Error, Error::Success, int>;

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

        template<typename TargetType, typename... Types>
        static constexpr bool is_included_prototype() { return (std::is_same_v<TargetType, Types> || ...); }

        template<typename TargetType>
        static constexpr bool is_included() { return is_included_prototype<TargetType, VkStructureType>(); }

        template<Usage::Value usage, typename Element, typename Function, typename... Types>
        static Elements<Element> function(Function&&, Types&&...);

        private:
        template<u32 MaxSize, typename RequiredType, typename Type, typename... Types>
        static constexpr void get_arg(RequiredType&, const Type&, const Types&...);

        template<bool is_with_check, u32 MaxSize, u32 Offset, typename Function, typename Type, typename... Types>
        static void call_function(Result&, Function&&, Type&&, Types&&...);

        template<typename Type, typename... Types>
        static constexpr u32 get_offset_prototype();

        template<typename... Types>
        static constexpr u32 get_offset();
    };

    struct ModificationsObject {
        using Modification = std::string;

        std::set<Modification>     modifications;
        std::string_view           object_name;

        const ModificationsObject* p_compare_modifications = nullptr;

        bool add(const Modification&);
        bool add(const ModificationsObject&);

        constexpr void set_compare(const ModificationsObject&);

        constexpr void reset();
    };
};

#include "core/modifications_object.hpp"
#include "core/get_function_elements.hpp"

namespace Vulkan {
    struct Instance {
        struct Extensions : public ModificationsObject {
            Extensions() { this->object_name = "INSTANCE EXTENSIONS"; }
            Result add(const Modification& extension) { return dynamic_cast<ModificationsObject*>(this)->add(extension) ? Error::Success : Error::ExtensionNotPresent; }
            Result add(const Extensions& extensions)  { return dynamic_cast<ModificationsObject*>(this)->add(extensions) ? Error::Success : Error::ExtensionNotPresent; }
            Result set();
        };

        struct Layers : public ModificationsObject {
            Layers() { this->object_name = "INSTANCE LAYERS"; }
            Result add(const Modification& layer) { return dynamic_cast<ModificationsObject*>(this)->add(layer) ? Error::Success : Error::LayerNotPresent; }
            Result add(const Extensions& layers)  { return dynamic_cast<ModificationsObject*>(this)->add(layers) ? Error::Success : Error::LayerNotPresent; }
            Result set();
        };

        VkInstance handle = nullptr;

        Extensions extensions, instance_extensions;
        Layers     layers,     instance_layers;

        PFN_vkGetPhysicalDeviceDescriptorSizeEXT get_descriptor_size        = nullptr;
        PFN_vkWriteResourceDescriptorsEXT        write_resource_descriptors = nullptr;
        PFN_vkCreateShadersEXT                   create_shaders             = nullptr;
        PFN_vkDestroyShaderEXT                   destroy_shader             = nullptr;
        PFN_vkCmdBindShadersEXT                  cmd_bind_shaders           = nullptr;
        PFN_vkCmdBindResourceHeapEXT             cmd_bind_resource_heap     = nullptr;

        Result create();

        Instance();

        Instance(const Instance&) = delete;
        Instance(Instance&&)      = delete;

        Instance& operator = (const Instance&) = delete;
        Instance& operator = (Instance&&)      = delete;

        ~Instance();

        template<typename Function>
        Result load(Function);

        constexpr operator VkInstance() { return this->handle; }

        constexpr bool is_valid()   { return !this->is_invalid(); }
        constexpr bool is_invalid() { return this->handle == nullptr; }
    };

    struct Device;
    struct Fence;

    struct Queue {
        struct Usage {
            using Value = VkQueueFlags;
            enum : Value {
                Graphics = VK_QUEUE_GRAPHICS_BIT,
                Compute  = VK_QUEUE_COMPUTE_BIT,
                Transfer = VK_QUEUE_TRANSFER_BIT
            };
        };

        Device*       p_device     = nullptr;
        VkQueue       handle       = nullptr;
        VkCommandPool command_pool = nullptr;
        u32           index        = VK_QUEUE_FLAG_BITS_MAX_ENUM;

        Queue() {}

        Queue(const Queue&) = delete;
        Queue(Queue&&)      = delete;

        Queue& operator = (const Queue&) = delete;
        Queue& operator = (Queue&&)      = delete;

        ~Queue();

        constexpr operator VkQueue() { return this->handle; }

        Result submit(const std::vector<VkSubmitInfo2>& submit_info, Fence);
        Result submit(const std::vector<VkSubmitInfo2>& submit_info);

        Result submit_wait(const std::vector<VkCommandBuffer>&);

        Result wait_completion();

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr; }

        constexpr Device&   get_device();
        constexpr Instance& get_instance();

        constexpr void reset_items();
    };

    struct PhysicalDevice {
        struct Extensions : public ModificationsObject {
            Extensions() { this->object_name = "PHYSICAL DEVICE EXTENSIONS"; }
            Result add(const Modification& extension) { return dynamic_cast<ModificationsObject*>(this)->add(extension) ? Error::Success : Error::ExtensionNotPresent; }
            Result add(const Extensions& extensions)  { return dynamic_cast<ModificationsObject*>(this)->add(extensions) ? Error::Success : Error::ExtensionNotPresent; }
            Result set(PhysicalDevice&);
        };

        VkPhysicalDevice handle = nullptr;

        Extensions physical_device_extensions;

        VkPhysicalDeviceDescriptorHeapPropertiesEXT descriptor_heap_properties { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT };

        Result get(Instance&);

        constexpr operator VkPhysicalDevice() { return this->handle; }

        VkPhysicalDeviceProperties get_properties();

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr; }
    };

    struct Device {
        struct Features {
            struct Feature {
                VkStructureType structure_type;
                Feature*        p_next_feature = nullptr;
            };

            Feature* p_first_feature = nullptr;
            Feature* p_last_feature  = nullptr;

            ~Features();

            template<typename _Feature>
            void add(_Feature);
        };

        VkDevice        handle            = nullptr;
        Instance*       p_instance        = nullptr;
        VmaAllocator    allocator         = nullptr;
        PhysicalDevice* p_physical_device = nullptr;

        PhysicalDevice::Extensions extensions;
        Features                   features;

        std::vector<std::pair<Queue*, Queue::Usage::Value>> queues;

        Result create(Instance&);

        ~Device();

        Device() {}

        Device(const Device&) = delete;
        Device(Device&&)      = delete;

        Device& operator = (const Device&) = delete;
        Device& operator = (Device&&)      = delete;

        constexpr operator VkDevice() { return this->handle; }

        Result wait_completion();

        constexpr void set(PhysicalDevice&);
        constexpr void add(Queue& queue, Queue::Usage::Value mask) { this->queues.push_back({&queue, mask}); }

        template<typename Function>
        Result load(Function&&);

        constexpr bool is_valid()   const { return !this->is_invalid();     }
        constexpr bool is_invalid() const { return this->handle == nullptr; }

        constexpr Instance&       get_instance()        { return *this->p_instance;        }
        constexpr PhysicalDevice& get_physical_device() { return *this->p_physical_device; }

        constexpr void reset_items();
    };

    struct Descriptor {
        struct ResourceHeap;
    };
};

#include "core/instance.hpp"
#include "core/device.hpp"
#include "core/command_buffer.hpp"
#include "core/fences.hpp"
#include "core/semaphores.hpp"
#include "core/buffer.hpp"
#include "core/image.hpp"
#include "core/descriptor_heap.hpp"
#include "core/shader.hpp"
#include "core/memory_barrier.hpp"
