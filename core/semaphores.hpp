namespace Vulkan {
    class Semaphore {
        template<u32>
        friend struct Semaphores;

        VkSemaphore* p_semaphore = nullptr;
        Device*      p_device    = nullptr;
        public:
        constexpr Semaphore() {}
        constexpr Semaphore(VkSemaphore&, Device&);

        constexpr operator VkSemaphore()  { return this->p_semaphore ? *this->p_semaphore : nullptr; }
        constexpr VkSemaphore* get_data() { return this->p_semaphore; }

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->p_semaphore == nullptr || this->p_device == nullptr; }

        constexpr Device&   get_device()   { return *this->p_device; }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }
    };

    template<u32 count>
    class Semaphores {
        std::array<VkSemaphore, count> semaphores {};
        Device*                        p_device = nullptr;
        public:
        Result create(Device&);

        constexpr Semaphores() {}
        ~Semaphores();

        constexpr Semaphores(Semaphores&&)       noexcept;
        constexpr void operator = (Semaphores&&) noexcept;

        constexpr Semaphore operator [] (u32 index);

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->p_device == nullptr; }

        constexpr Device&   get_device()   { return *this->p_device; }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        constexpr void reset_items();
    };

    template<>
    class Semaphores<0> {
        std::vector<VkSemaphore> semaphores;
        Device*                  p_device = nullptr;
        public:
        Result create(Device&, u32 count);

        constexpr Semaphores() {}
        ~Semaphores();

        constexpr Semaphores(Semaphores&&)       noexcept;
        constexpr void operator = (Semaphores&&) noexcept;

        constexpr Semaphore operator [] (u32 index);

        constexpr bool is_valid()   const { return !this->is_invalid(); }
        constexpr bool is_invalid() const { return this->p_device == nullptr; }

        constexpr Device&   get_device()   { return *this->p_device; }
        constexpr Instance& get_instance() { return this->get_device().get_instance(); }

        constexpr void reset_items();
    };
};

constexpr Vulkan::Semaphore::Semaphore(VkSemaphore& semaphore, Device& device) {
    this->p_semaphore = &semaphore;
    this->p_device    = &device;
}


template<Vulkan::u32 count>
constexpr void Vulkan::Semaphores<count>::reset_items() {
    this->semaphores.fill({});
    this->p_device = nullptr;
}

template<Vulkan::u32 count>
Vulkan::Semaphores<count>::~Semaphores() {
    if (this->is_valid()) {
        for (auto& semaphore : this->semaphores) if (semaphore != nullptr) vkDestroySemaphore(this->get_device(), semaphore, nullptr);

    } else logger.warning("SEMAPHORES-ARRAY : NON VALID OBJECT CALLED DESTRUCTOR", "");

    this->reset_items();
}

template<Vulkan::u32 count>
constexpr Vulkan::Semaphores<count>::Semaphores(Semaphores&& semaphores) noexcept {
    this->operator = (std::move(semaphores));
}

template<Vulkan::u32 count>
constexpr void Vulkan::Semaphores<count>::operator = (Semaphores&& semaphores) noexcept {
    this->semaphores = std::move(semaphores.semaphores);
    this->p_device   = semaphores.p_device;

    semaphores.reset_items();
}

template<Vulkan::u32 count>
Vulkan::Result Vulkan::Semaphores<count>::create(Device& device) {
    if (device.is_invalid()) {
        logger.warning("SEMAPHORES-ARRAY : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    this->p_device = &device;

    VkSemaphoreCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    };

    for (auto& semaphore : this->semaphores) {
        Result result = vkCreateSemaphore(device, &create_info, nullptr, &semaphore);

        if (result.is_invalid()) {
            logger.warning("SEMAPHORES-ARRAY : FAILED TO CREATE", "ERROR: {}", result.get_name());
            this->~Semaphores();
            return result;
        }
    }

    return Error::Success;
}

template<Vulkan::u32 count>
constexpr Vulkan::Semaphore Vulkan::Semaphores<count>::operator [] (u32 index) {
    if (index >= this->semaphores.size()) logger.warning("SEMAPHORES-ARRAY : INDEX OUT OF BOUNCE", "INDEX: {}, SIZE: {}", index, this->semaphores.size());

    return { this->semaphores[index], this->get_device() };
}



constexpr void Vulkan::Semaphores<0>::reset_items() {
    this->semaphores.clear();
    this->p_device = nullptr;
}

Vulkan::Semaphores<0>::~Semaphores() {
    if (this->is_valid()) {
        for (auto& semaphore : this->semaphores) if (semaphore != nullptr) vkDestroySemaphore(this->get_device(), semaphore, nullptr);

    } else logger.warning("SEMAPHORES-VECTOR : NON-VALID OBJECT CALLED DESTRUCTOR", "");

    this->reset_items();
}

constexpr Vulkan::Semaphores<0>::Semaphores(Semaphores&& semaphores) noexcept {
    this->operator = (std::move(semaphores));
}

constexpr void Vulkan::Semaphores<0>::operator = (Semaphores&& semaphores) noexcept {
    this->semaphores = std::move(semaphores.semaphores);
    this->p_device   = semaphores.p_device;

    semaphores.reset_items();
}

Vulkan::Result Vulkan::Semaphores<0>::create(Device& device, u32 count) {
    if (device.is_invalid()) {
        logger.warning("SEMAPHORES-VECTOR : TO FUNCTION \"create\" PASSED INVALID DEVICE", "");
        return Error::InvalidDevice;
    }

    this->semaphores.resize(count);
    this->p_device = &device;

    VkSemaphoreCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };

    for (auto& semaphore : this->semaphores) {
        Result result = vkCreateSemaphore(device, &create_info, nullptr, &semaphore);

        if (result.is_invalid()) {
            logger.warning("SEMAPHORES-VECTOR : FAILED TO CREATE", "ERROR: {}", result.get_name());
            this->~Semaphores();
            return result;
        }
    }

    return Error::Success;
}

constexpr Vulkan::Semaphore Vulkan::Semaphores<0>::operator [] (u32 index) {
    if (index >= this->semaphores.size()) logger.warning("SEMAPHORES-VECTOR : INDEX OUT OF BOUNCE", "INDEX: {}, SIZE: {}", index, this->semaphores.size());

    return { this->semaphores[index], this->get_device() };
}
