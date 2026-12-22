namespace Vulkan {
    struct Surface {
        struct Info {
            Result                    result;
            VkSurfaceCapabilities2KHR capabilities;
            VkPresentModeKHR          present_mode;
            VkSurfaceFormat2KHR       format;
        };

        VkSurfaceKHR handle   = nullptr;
        Device*      p_device = nullptr;

        constexpr Surface() {}
        ~Surface();

        constexpr Surface(Surface&&)          noexcept;
        constexpr void operator = (Surface&&) noexcept;

        Info get_info(VkFormat target_format, VkColorSpaceKHR target_color_space, VkPresentModeKHR target_present_mode);

        operator VkSurfaceKHR() { return this->handle; }

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->handle == nullptr || this->p_device == nullptr; }

        constexpr Device&   get_device()   { return *this->p_device; }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        constexpr void reset_items();
    };
};

constexpr Vulkan::Surface::Surface(Surface&& surface) noexcept {
    this->handle   = surface.handle;
    this->p_device = surface.p_device;

    surface.reset_items();
}

constexpr void Vulkan::Surface::operator = (Surface&& surface) noexcept {
    this->handle   = surface.handle;
    this->p_device = surface.p_device;

    surface.reset_items();
}

constexpr void Vulkan::Surface::reset_items() {
    this->handle   = nullptr;
    this->p_device = nullptr;
}

Vulkan::Surface::~Surface() {
    if (this->is_valid()) {
        vkDestroySurfaceKHR(this->get_device().get_instance(), this->handle, nullptr);

        this->reset_items();

    } else logger.warning("SURFACE : NON-VALID OBJECT CALLED DESTRUCTOR", "");
}

Vulkan::Surface::Info Vulkan::Surface::get_info(VkFormat target_format, VkColorSpaceKHR target_color_space, VkPresentModeKHR target_present_mode) {
    if (this->is_invalid()) {
        logger.warning("SURFACE : FUNCTION \"get_info\" WAS CALLED BY INVALID SURFACE", "");
        return { .result = Error::InvalidSurface };
    }

    VkSurfaceCapabilities2KHR selected_capabilities {
        .sType = VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR
    };

    VkPhysicalDeviceSurfaceInfo2KHR surface_info {
        .sType   = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR,
        .surface = this->handle
    };

    Result capabilities_result = vkGetPhysicalDeviceSurfaceCapabilities2KHR(this->p_device->get_physical_device(), &surface_info, &selected_capabilities);

    if (capabilities_result.is_invalid()) {
        logger.warning("SURFACE : IN FUNCTION \"get_info\" FAILED TO GET SURFACE CAPABILITIES", "ERROR: {}", capabilities_result.get_name());
        return { .result = capabilities_result };
    }

    auto [format_result, surface_formats] = GetElements::function<GetElements::Usage::WithCheck | GetElements::Usage::RequiredStructureType, VkSurfaceFormat2KHR>(vkGetPhysicalDeviceSurfaceFormats2KHR, VK_STRUCTURE_TYPE_SURFACE_FORMAT_2_KHR, this->p_device->get_physical_device(), &surface_info);

    if (format_result.is_invalid()) {
        logger.warning("SURFACE : IN FUNCTION \"get_info\" FAILED TO GET SURFACE FORMATS", "ERROR: {}", format_result.get_name());
        return { .result = format_result };
    }

    VkSurfaceFormat2KHR selected_format { .sType = VK_STRUCTURE_TYPE_MAX_ENUM };

    for (auto surface_format : surface_formats) {
        if (surface_format.surfaceFormat.format == target_format && surface_format.surfaceFormat.colorSpace == target_color_space) {
            selected_format = surface_format;
            break;
        }
    }

    if (selected_format.sType == VK_STRUCTURE_TYPE_MAX_ENUM) {
        logger.warning("SURFACE", "IN FUNCTION \"get_info\" FAILED TO GET TARGET FORMAT AND COLOR SPACE");
        return { .result = Error::NoTargetValue };
    }

    auto [present_mode_result, present_modes] = GetElements::function<GetElements::Usage::WithCheck, VkPresentModeKHR>(vkGetPhysicalDeviceSurfacePresentModesKHR, this->p_device->get_physical_device(), this->handle);

    if (present_mode_result.is_invalid()) {
        logger.warning("SURFACE : IN FUNCTION \"get_info\" FAILED TO GET PRESENT MODES", "ERROR: {}", present_mode_result.get_name());
        return { .result = present_mode_result };
    }

    VkPresentModeKHR selected_present_mode = VK_PRESENT_MODE_MAX_ENUM_KHR;

    for (auto present_mode : present_modes) {
        if (present_mode == target_present_mode) {
            selected_present_mode = present_mode;
            break;
        }
    }

    if (selected_present_mode == VK_PRESENT_MODE_MAX_ENUM_KHR) {
        logger.warning("SURFACE : FAILED IN FUNCTION \"get_info\" TO GET TARGET PRESENT MODE", "");
        return { .result = Error::NoTargetValue };
    }

    return {
        .result       = Error::Success,
        .capabilities = selected_capabilities,
        .present_mode = selected_present_mode,
        .format       = selected_format
    };
}