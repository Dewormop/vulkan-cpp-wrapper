enum class Error {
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

    NoTargetArguments                         = -29,
    GlfwInitializationFailed                  = -30,

    OutOfBounce                               = -31,
    InvalidParameter                          = -32,
    InvalidDeviceAddress                      = -33,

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
constexpr std::string_view ResultType<Error, Error::Success, int>::get_name() const {
    switch (static_cast<Error>(this->value)) {
        case Error::InvalidQueue:                              return "InvalidQueue";
        case Error::InvalidDevice:                             return "InvalidDevice";
        case Error::InvalidInstance:                           return "InvalidInstance";
        case Error::InvalidPath:                               return "InvalidPath";
        case Error::InvalidDescriptorHeap:                     return "InvalidDescriptorHeap";
        case Error::InvalidBuffer:                             return "InvalidBuffer";
        case Error::InvalidImage:                              return "InvalidImage";
        case Error::InvalidCommandBuffer:                      return "InvalidCommandBuffer";
        case Error::InvalidSemaphore:                          return "InvalidSemaphore";
        case Error::InvalidSemaphores:                         return "InvalidSemaphores";
        case Error::InvalidFence:                              return "InvalidFence";
        case Error::InvalidFences:                             return "InvalidFences";

        case Error::NoTargetArguments:                         return "NoTargetArguments";
        case Error::OutOfBounce:                               return "OutOfBounce";
        case Error::InvalidParameter:                          return "InvalidParameter";
        case Error::InvalidDeviceAddress:                      return "InvalidDeviceAddress";

        case Error::InvalidWindow:                             return "InvalidWindow";
        case Error::InvalidSurface:                            return "InvalidSurface";
        case Error::InvalidSwapchain:                          return "InvalidSwapchain";

        case Error::GlfwInitializationFailed:                  return "GlfwInitializationFailed";

        case Error::Success:                                   return "Success";
        case Error::NotReady:                                  return "NotReady";
        case Error::Timeout:                                   return "Timeout";
        case Error::EventSet:                                  return "EventSet";
        case Error::EventReset:                                return "EventReset";
        case Error::Incomplete:                                return "Incomplete";
        case Error::OutOfHostMemory:                           return "OutOfHostMemory";
        case Error::OutOfDeviceMemory:                         return "OutOfDeviceMemory";
        case Error::VulkanInitializationFailed:                return "VulkanInitializationFailed";
        case Error::DeviceLost:                                return "DeviceLost";
        case Error::MemoryMapFailed:                           return "MemoryMapFailed";
        case Error::LayerNotPresent:                           return "LayerNotPresent";
        case Error::ExtensionNotPresent:                       return "ExtensionNotPresent";
        case Error::FeatureNotPresent:                         return "FeatureNotPresent";
        case Error::IncompatibleDriver:                        return "IncompatibleDriver";
        case Error::TooManyObjects:                            return "TooManyObjects";
        case Error::FormatNotSupported:                        return "FormatNotSupported";
        case Error::FragmentedPool:                            return "FragmentedPool";
        case Error::Unknown:                                   return "Unknown";
        case Error::OutOfPoolMemory:                           return "OutOfPoolMemory";
        case Error::InvalidExternalHandle:                     return "InvalidExternalHandle";
        case Error::Fragmentation:                             return "Fragmentation";
        case Error::InvalidOpaqueCaptureAddress:               return "InvalidOpaqueCaptureAddress";
        case Error::PipelineCompileRequired:                   return "PipelineCompileRequired";
        case Error::NotPermitted:                              return "NotPermitted";
        case Error::SurfaceLostKHR:                            return "SurfaceLostKHR";
        case Error::NativeWindowInUseKHR:                      return "NativeWindowInUseKHR";
        case Error::SuboptimalKHR:                             return "SuboptimalKHR";
        case Error::OutOfDateKHR:                              return "OutOfDateKHR";
        case Error::IncompatibleDisplayKHR:                    return "IncompatibleDisplayKHR";
        case Error::ValidationFailedExt:                       return "ValidationFailedExt";
        case Error::InvalidShaderNv:                           return "InvalidShaderNv";
        case Error::ImageUsageNotSupportedKHR:                 return "ImageUsageNotSupportedKHR";
        case Error::VideoPictureLayoutNotSupportedKHR:         return "VideoPictureLayoutNotSupportedKHR";
        case Error::VideoProfileOperationNotSupportedKHR:      return "VideoProfileOperationNotSupportedKHR";
        case Error::VideoProfileFormatNotSupportedKHR:         return "VideoProfileFormatNotSupportedKHR";
        case Error::VideoProfileCodecNotSupportedKHR:          return "VideoProfileCodecNotSupportedKHR";
        case Error::VideoStdVersionNotSupportedKHR:            return "VideoStdVersionNotSupportedKHR";
        case Error::InvalidDrmFormatModifierPlaneLayoutExt:    return "InvalidDrmFormatModifierPlaneLayoutExt";
        case Error::FullScreenExclusiveModeLostExt:            return "FullScreenExclusiveModeLostExt";
        case Error::ThreadIdleKHR:                             return "ThreadIdleKHR";
        case Error::ThreadDoneKHR:                             return "ThreadDoneKHR";
        case Error::OperationDeferredKHR:                      return "OperationDeferredKHR";
        case Error::OperationNotDeferredKHR:                   return "OperationNotDeferredKHR";
        case Error::InvalidVideoStdParametersKHR:              return "InvalidVideoStdParametersKHR";
        case Error::CompressionExhaustedExt:                   return "CompressionExhaustedExt";
        case Error::IncompatibleShaderBinaryExt:               return "IncompatibleShaderBinaryExt";
        case Error::PipelineBinaryMissingKHR:                  return "PipelineBinaryMissingKHR";
        case Error::NotEnoughSpaceKHR:                         return "NotEnoughSpaceKHR";
        case Error::ResultMaxEnum:                             return "ResultMaxEnum";
    }

    return "RESULT-WRONG-VALUE";
}