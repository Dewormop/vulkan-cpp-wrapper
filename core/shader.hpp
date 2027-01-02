namespace Vulkan {
    struct Shader {
        struct Stage {
            using Value = VkShaderStageFlags;
            enum Type : Value {
                Vertex                 = VK_SHADER_STAGE_VERTEX_BIT,
                TessellationControl    = VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT,
                TessellationEvaluation = VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT,
                Geometry               = VK_SHADER_STAGE_GEOMETRY_BIT,
                Fragment               = VK_SHADER_STAGE_FRAGMENT_BIT,
                Compute                = VK_SHADER_STAGE_COMPUTE_BIT,
                AllGraphics            = VK_SHADER_STAGE_ALL_GRAPHICS,
                All                    = VK_SHADER_STAGE_ALL,
                RaygenKHR              = VK_SHADER_STAGE_RAYGEN_BIT_KHR,
                AnyHitKHR              = VK_SHADER_STAGE_ANY_HIT_BIT_KHR,
                ClosestHitKHR          = VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR,
                MissKHR                = VK_SHADER_STAGE_MISS_BIT_KHR,
                IntersectionKHR        = VK_SHADER_STAGE_INTERSECTION_BIT_KHR,
                CallableKHR            = VK_SHADER_STAGE_CALLABLE_BIT_KHR,
                TaskKHR                = VK_SHADER_STAGE_TASK_BIT_EXT,
                MeshKHR                = VK_SHADER_STAGE_MESH_BIT_EXT,
            };
        };

        VkShaderEXT handle   = nullptr;
        Device*     p_device = nullptr;

        Stage::Type current_stage;

        Shader() {}
        ~Shader();

        Result create(Device&, std::string_view main_name, std::string_view shader_path, Stage::Type stage);

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr; }

        constexpr Device& get_device() { return *this->p_device; }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        constexpr void reset_items();
    };
};

constexpr void Vulkan::Shader::reset_items() {
    this->handle        = nullptr;
    this->p_device      = nullptr;
    this->current_stage = {};
}

Vulkan::Shader::~Shader() {
    if (this->is_valid()) {
        this->get_instance().destroy_shader(this->get_device(), this->handle, nullptr);

    } else logger.warning("SHADER : NON-VALID OBJECT CALLED DESTRUCTOR", "");

    this->reset_items();
}

Vulkan::Result Vulkan::Shader::create(Device& device, std::string_view main_name, std::string_view shader_path, Stage::Type stage) {
    if (device.is_invalid()) {
        logger.warning("SHADER : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    this->p_device      = &device;
    this->current_stage = stage;

    if (this->get_instance().create_shaders == nullptr) {
        logger.warning("SHADER : FUNCTION \"create_shaders\" WASN'T LOADED", "");
        return Error::UnloadedFunction;
    }

    std::ifstream file_object(shader_path.data(), std::ios::ate | std::ios::binary);

    if (!file_object.is_open()) {
        logger.warning("SHADER : TO FUNCTION \"create\" PASSED INVALID SHADER PATH", "");
        return Error::InvalidPath;
    }

    std::vector<char> file_data(file_object.tellg());

    file_object.seekg(std::ios::beg);

    file_object.read(file_data.data(), file_data.size());

    VkShaderCreateInfoEXT create_info {
        .sType    = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT,
        .flags    = VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT,
        .stage    = static_cast<VkShaderStageFlagBits>(stage),
        .codeType = VK_SHADER_CODE_TYPE_SPIRV_EXT,
        .codeSize = file_data.size(),
        .pCode    = file_data.data(),
        .pName    = main_name.data()
    };

    Result result = this->get_instance().create_shaders(this->get_device(), 1, &create_info, nullptr, &this->handle);

    if (result.is_invalid()) {
        logger.warning("SHADER : FAILED TO CREATE SHADER", "ERROR: {}");
        this->reset_items();
    }

    return result;
}

// namespace Vulkan {
//     struct Shader {

//         VkShaderEXT           handle   = nullptr;
//         Device*               p_device = nullptr;
//         VkShaderStageFlagBits stage    = VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM;

//         Result create(Descriptor::Heap&, std::string_view main_name, std::string_view shader_path, Stage::Type stage, Stage::Value next_stage = 0);

//         constexpr Shader() {}
//         ~Shader();

//         constexpr Shader(Shader&&)           noexcept;
//         constexpr void operator = (Shader&&) noexcept;

//         constexpr bool is_valid()   const { return !this->is_invalid(); }
//         constexpr bool is_invalid() const { return this->handle == nullptr || this->p_device == nullptr; }

//         constexpr Device&   get_device()   { return *this->p_device; }
//         constexpr Instance& get_instance() { return this->get_device().get_instance(); }

//         constexpr void reset_items();
//     };
// };

// constexpr void Vulkan::Shader::reset_items() {
//     this->handle   = nullptr;
//     this->p_device = nullptr;
//     this->stage    = VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM;
// }

// constexpr Vulkan::Shader::Shader(Shader&& shader) noexcept {
//     this->operator = (std::move(shader));
// }

// constexpr void Vulkan::Shader::operator = (Shader&& shader) noexcept {
//     this->handle   = shader.handle;
//     this->p_device = shader.p_device;
//     this->stage    = shader.stage;

//     shader.reset_items();
// }

// Vulkan::Shader::~Shader() {
//     if (this->is_valid()) {
//         if (this->get_instance().destroy_shader == nullptr) logger.warning("SHADER : FUNCTION \"destroy_shader\" WASN'T LOADED", "");

//         this->get_instance().destroy_shader(this->get_device(), this->handle, nullptr);

//         this->reset_items();

//     } else logger.warning("SHADER : NON-VALID OBJECT CALLED DESTRUCTOR", "");
// }

// Vulkan::Result Vulkan::Shader::create(Descriptor::Heap& descriptor, std::string_view main_name, std::string_view shader_path, Stage::Type stage, Stage::Value next_stage) {    
//     if (descriptor.is_invalid()) {
//         logger.warning("SHADER : TO FUNCTION \"create\" PASSED INVALID DESCRIPTOR HEAP", "");
//         return Error::InvalidDescriptorHeap;
//     }

//     if (this->get_instance().create_shaders == nullptr) {
//         logger.warning("SHADER : FUNCTION \"create_shaders\" WASN'T LOADED", "");
//         return Error::UnloadedFunction;
//     }

//     std::ifstream file_object(shader_path.data(), std::ios::ate | std::ios::binary);

//     if (!file_object.is_open()) {
//         logger.warning("SHADER : TO FUNCTION \"create\" PASSED INVALID SHADER PATH", "");
//         return Error::InvalidPath;
//     }

//     this->p_device = &descriptor.get_device();
//     this->stage    = static_cast<VkShaderStageFlagBits>(stage);

//     std::vector<char> file_data(file_object.tellg());

//     file_object.seekg(std::ios::beg);

//     file_object.read(file_data.data(), file_data.size());

//     std::vector<VkDescriptorSetAndBindingMappingEXT> mappings_info(descriptor.resources_additional_info.size());

//     for (u32 i = 0; i < descriptor.resources_additional_info.size(); ++i) {
//         mappings_info[i] = VkDescriptorSetAndBindingMappingEXT {
//             .sType         = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT,
//             .descriptorSet = 0,
//             .firstBinding  = i,
//             .bindingCount  = descriptor.resources_additional_info[i].elements_count,
//             .resourceMask  = static_cast<VkSpirvResourceTypeFlagsEXT>(descriptor.resources_additional_info[i].type),
//             .source        = VkDescriptorMappingSourceEXT::VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_CONSTANT_OFFSET_EXT,
//             .sourceData    = VkDescriptorMappingSourceDataEXT {
//                 .constantOffset = VkDescriptorMappingSourceConstantOffsetEXT {
//                     .heapOffset      = static_cast<u32>(descriptor.reserved_range + descriptor.descriptor_size * i),
//                     .heapArrayStride = static_cast<u32>(descriptor.descriptor_size)
//                 }
//             }
//         };
//     }

//     VkShaderDescriptorSetAndBindingMappingInfoEXT resources_info {
//         .sType        = VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT,
//         .mappingCount = static_cast<u32>(mappings_info.size()),
//         .pMappings    = mappings_info.data()
//     };

//     VkShaderCreateInfoEXT create_info {
//         .sType     = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT,
//         .pNext     = &resources_info,
//         .flags     = VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT,
//         .stage     = static_cast<VkShaderStageFlagBits>(stage),
//         .nextStage = next_stage,
//         .codeType  = VK_SHADER_CODE_TYPE_SPIRV_EXT,
//         .codeSize  = file_data.size(),
//         .pCode     = file_data.data(),
//         .pName     = main_name.data()
//     };

//     Result result = this->get_instance().create_shaders(this->get_device(), 1, &create_info, nullptr, &this->handle);

//     if (result.is_invalid()) {
//         logger.warning("SHADER : FAILED TO CREATE", "ERROR: {}", result.get_name());
//         this->reset_items();
//     }

//     return result;
// }
