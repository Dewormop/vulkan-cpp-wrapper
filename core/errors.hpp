enum class Vulkan::Error {
    InvalidQueue                              = -14,
    InvalidDevice                             = -15,
    InvalidInstance                           = -16,
    InvalidPath                               = -17,
    InvalidDescriptorHeap                     = -18,
    InvalidBuffer                             = -19,
    InvalidImage                              = -20,
    InvalidCommandBuffer                      = -21,
    InvalidSemaphore                          = -22,
    InvalidSemaphores                         = -23,
    InvalidFence                              = -24,
    InvalidFences                             = -25,

    InvalidWindow                             = -26,
    InvalidSurface                            = -27,
    InvalidSwapchain                          = -28,

    GlfwInitializationFailed                  = -29,

    OutOfBounce                               = -30,

    InvalidParameter                          = -31,
    InvalidDeviceAddress                      = -32,
    InvalidPhysicalDevice                     = -33,

    UnloadedFunction                          = -34,
    NoTargetValue                             = -35,

    Success                                   = VK_SUCCESS,
    NotReady                                  = VK_NOT_READY,
    Timeout                                   = VK_TIMEOUT,
    EventSet                                  = VK_EVENT_SET,
    EventReset                                = VK_EVENT_RESET,
    Incomplete                                = VK_INCOMPLETE,
    OutOfHostMemory                           = VK_ERROR_OUT_OF_HOST_MEMORY,
    OutOfDeviceMemory                         = VK_ERROR_OUT_OF_DEVICE_MEMORY,
    VulkanInitializationFailed                = VK_ERROR_INITIALIZATION_FAILED,
    DeviceLost                                = VK_ERROR_DEVICE_LOST,
    MemoryMapFailed                           = VK_ERROR_MEMORY_MAP_FAILED,
    LayerNotPresent                           = VK_ERROR_LAYER_NOT_PRESENT,
    ExtensionNotPresent                       = VK_ERROR_EXTENSION_NOT_PRESENT,
    FeatureNotPresent                         = VK_ERROR_FEATURE_NOT_PRESENT,
    IncompatibleDriver                        = VK_ERROR_INCOMPATIBLE_DRIVER,
    TooManyObjects                            = VK_ERROR_TOO_MANY_OBJECTS,
    FormatNotSupported                        = VK_ERROR_FORMAT_NOT_SUPPORTED,
    FragmentedPool                            = VK_ERROR_FRAGMENTED_POOL,
    Unknown                                   = VK_ERROR_UNKNOWN,
    OutOfPoolMemory                           = VK_ERROR_OUT_OF_POOL_MEMORY,
    InvalidExternalHandle                     = VK_ERROR_INVALID_EXTERNAL_HANDLE,
    Fragmentation                             = VK_ERROR_FRAGMENTATION,
    InvalidOpaqueCaptureAddress               = VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS,
    PipelineCompileRequired                   = VK_PIPELINE_COMPILE_REQUIRED,
    NotPermitted                              = VK_ERROR_NOT_PERMITTED,
    SurfaceLostKHR                            = VK_ERROR_SURFACE_LOST_KHR,
    NativeWindowInUseKHR                      = VK_ERROR_NATIVE_WINDOW_IN_USE_KHR,
    SuboptimalKHR                             = VK_SUBOPTIMAL_KHR,
    OutOfDateKHR                              = VK_ERROR_OUT_OF_DATE_KHR,
    IncompatibleDisplayKHR                    = VK_ERROR_INCOMPATIBLE_DISPLAY_KHR,
    ValidationFailedExt                       = VK_ERROR_VALIDATION_FAILED_EXT,
    InvalidShaderNv                           = VK_ERROR_INVALID_SHADER_NV,
    ImageUsageNotSupportedKHR                 = VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR,
    VideoPictureLayoutNotSupportedKHR         = VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR,
    VideoProfileOperationNotSupportedKHR      = VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR,
    VideoProfileFormatNotSupportedKHR         = VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR,
    VideoProfileCodecNotSupportedKHR          = VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR,
    VideoStdVersionNotSupportedKHR            = VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR,
    InvalidDrmFormatModifierPlaneLayoutExt    = VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT,
    FullScreenExclusiveModeLostExt            = VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT,
    ThreadIdleKHR                             = VK_THREAD_IDLE_KHR,
    ThreadDoneKHR                             = VK_THREAD_DONE_KHR,
    OperationDeferredKHR                      = VK_OPERATION_DEFERRED_KHR,
    OperationNotDeferredKHR                   = VK_OPERATION_NOT_DEFERRED_KHR,
    InvalidVideoStdParametersKHR              = VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR,
    CompressionExhaustedExt                   = VK_ERROR_COMPRESSION_EXHAUSTED_EXT,
    IncompatibleShaderBinaryExt               = VK_INCOMPATIBLE_SHADER_BINARY_EXT,
    PipelineBinaryMissingKHR                  = VK_PIPELINE_BINARY_MISSING_KHR,
    NotEnoughSpaceKHR                         = VK_ERROR_NOT_ENOUGH_SPACE_KHR,
    ResultMaxEnum                             = VK_RESULT_MAX_ENUM
};

template<>
constexpr std::string_view ResultType<Vulkan::Error, Vulkan::Error::Success, int>::get_name() const {
    switch (static_cast<Vulkan::Error>(this->value)) {
        case Vulkan::Error::InvalidQueue:                              return "InvalidQueue";
        case Vulkan::Error::InvalidDevice:                             return "InvalidDevice";
        case Vulkan::Error::InvalidInstance:                           return "InvalidInstance";
        case Vulkan::Error::InvalidPath:                               return "InvalidPath";
        case Vulkan::Error::InvalidDescriptorHeap:                     return "InvalidDescriptorHeap";
        case Vulkan::Error::InvalidBuffer:                             return "InvalidBuffer";
        case Vulkan::Error::InvalidImage:                              return "InvalidImage";
        case Vulkan::Error::InvalidCommandBuffer:                      return "InvalidCommandBuffer";
        case Vulkan::Error::InvalidSemaphore:                          return "InvalidSemaphore";
        case Vulkan::Error::InvalidSemaphores:                         return "InvalidSemaphores";
        case Vulkan::Error::InvalidFence:                              return "InvalidFence";
        case Vulkan::Error::InvalidFences:                             return "InvalidFences";

        case Vulkan::Error::OutOfBounce:                               return "OutOfBounce";
        case Vulkan::Error::InvalidParameter:                          return "InvalidParameter";
        case Vulkan::Error::InvalidDeviceAddress:                      return "InvalidDeviceAddress";

        case Vulkan::Error::InvalidWindow:                             return "InvalidWindow";
        case Vulkan::Error::InvalidSurface:                            return "InvalidSurface";
        case Vulkan::Error::InvalidSwapchain:                          return "InvalidSwapchain";

        case Vulkan::Error::GlfwInitializationFailed:                  return "GlfwInitializationFailed";

        case Vulkan::Error::Success:                                   return "Success";
        case Vulkan::Error::NotReady:                                  return "NotReady";
        case Vulkan::Error::Timeout:                                   return "Timeout";
        case Vulkan::Error::EventSet:                                  return "EventSet";
        case Vulkan::Error::EventReset:                                return "EventReset";
        case Vulkan::Error::Incomplete:                                return "Incomplete";
        case Vulkan::Error::OutOfHostMemory:                           return "OutOfHostMemory";
        case Vulkan::Error::OutOfDeviceMemory:                         return "OutOfDeviceMemory";
        case Vulkan::Error::VulkanInitializationFailed:                return "VulkanInitializationFailed";
        case Vulkan::Error::DeviceLost:                                return "DeviceLost";
        case Vulkan::Error::MemoryMapFailed:                           return "MemoryMapFailed";
        case Vulkan::Error::LayerNotPresent:                           return "LayerNotPresent";
        case Vulkan::Error::ExtensionNotPresent:                       return "ExtensionNotPresent";
        case Vulkan::Error::FeatureNotPresent:                         return "FeatureNotPresent";
        case Vulkan::Error::IncompatibleDriver:                        return "IncompatibleDriver";
        case Vulkan::Error::TooManyObjects:                            return "TooManyObjects";
        case Vulkan::Error::FormatNotSupported:                        return "FormatNotSupported";
        case Vulkan::Error::FragmentedPool:                            return "FragmentedPool";
        case Vulkan::Error::Unknown:                                   return "Unknown";
        case Vulkan::Error::OutOfPoolMemory:                           return "OutOfPoolMemory";
        case Vulkan::Error::InvalidExternalHandle:                     return "InvalidExternalHandle";
        case Vulkan::Error::Fragmentation:                             return "Fragmentation";
        case Vulkan::Error::InvalidOpaqueCaptureAddress:               return "InvalidOpaqueCaptureAddress";
        case Vulkan::Error::PipelineCompileRequired:                   return "PipelineCompileRequired";
        case Vulkan::Error::NotPermitted:                              return "NotPermitted";
        case Vulkan::Error::SurfaceLostKHR:                            return "SurfaceLostKHR";
        case Vulkan::Error::NativeWindowInUseKHR:                      return "NativeWindowInUseKHR";
        case Vulkan::Error::SuboptimalKHR:                             return "SuboptimalKHR";
        case Vulkan::Error::OutOfDateKHR:                              return "OutOfDateKHR";
        case Vulkan::Error::IncompatibleDisplayKHR:                    return "IncompatibleDisplayKHR";
        case Vulkan::Error::ValidationFailedExt:                       return "ValidationFailedExt";
        case Vulkan::Error::InvalidShaderNv:                           return "InvalidShaderNv";
        case Vulkan::Error::ImageUsageNotSupportedKHR:                 return "ImageUsageNotSupportedKHR";
        case Vulkan::Error::VideoPictureLayoutNotSupportedKHR:         return "VideoPictureLayoutNotSupportedKHR";
        case Vulkan::Error::VideoProfileOperationNotSupportedKHR:      return "VideoProfileOperationNotSupportedKHR";
        case Vulkan::Error::VideoProfileFormatNotSupportedKHR:         return "VideoProfileFormatNotSupportedKHR";
        case Vulkan::Error::VideoProfileCodecNotSupportedKHR:          return "VideoProfileCodecNotSupportedKHR";
        case Vulkan::Error::VideoStdVersionNotSupportedKHR:            return "VideoStdVersionNotSupportedKHR";
        case Vulkan::Error::InvalidDrmFormatModifierPlaneLayoutExt:    return "InvalidDrmFormatModifierPlaneLayoutExt";
        case Vulkan::Error::FullScreenExclusiveModeLostExt:            return "FullScreenExclusiveModeLostExt";
        case Vulkan::Error::ThreadIdleKHR:                             return "ThreadIdleKHR";
        case Vulkan::Error::ThreadDoneKHR:                             return "ThreadDoneKHR";
        case Vulkan::Error::OperationDeferredKHR:                      return "OperationDeferredKHR";
        case Vulkan::Error::OperationNotDeferredKHR:                   return "OperationNotDeferredKHR";
        case Vulkan::Error::InvalidVideoStdParametersKHR:              return "InvalidVideoStdParametersKHR";
        case Vulkan::Error::CompressionExhaustedExt:                   return "CompressionExhaustedExt";
        case Vulkan::Error::IncompatibleShaderBinaryExt:               return "IncompatibleShaderBinaryExt";
        case Vulkan::Error::PipelineBinaryMissingKHR:                  return "PipelineBinaryMissingKHR";
        case Vulkan::Error::NotEnoughSpaceKHR:                         return "NotEnoughSpaceKHR";
        case Vulkan::Error::ResultMaxEnum:                             return "ResultMaxEnum";
    }

    return "RESULT-WRONG-VALUE";
}
