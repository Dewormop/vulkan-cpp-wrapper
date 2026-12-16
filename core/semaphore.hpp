class Semaphore {
    template<u32>
    friend struct Semaphores;

    VkSemaphore* p_semaphore = nullptr;
    Device*      p_device    = nullptr;
    public:
    constexpr Semaphore(VkSemaphore&, Device&);

    constexpr operator VkSemaphore()  { return *this->p_semaphore; }
    constexpr VkSemaphore* get_data() { return this->p_semaphore; }

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->p_semaphore == nullptr || this->p_device == nullptr; }

    constexpr Device& get_device() { return *this->p_device; }
};

constexpr Semaphore::Semaphore(VkSemaphore& semaphore, Device& device) {
    this->p_semaphore = &semaphore;
    this->p_device    = &device;
}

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

    constexpr Device& get_device() { return *this->p_device; }

    constexpr void reset_items();
};

template<u32 count>
constexpr void Semaphores<count>::reset_items() {
    this->semaphores.fill({});
    this->p_device = nullptr;
}

template<u32 count>
Semaphores<count>::~Semaphores() {
    if (this->is_valid()) {
        for (auto& semaphore : this->semaphores) if (semaphore != nullptr) vkDestroySemaphore(this->get_device(), semaphore, nullptr);

        this->reset_items();

    } else if constexpr (!unsafe_log) logger.warning("SEMAPHORES-ARRAY", "NON VALID OBJECT CALLED DESTRUCTOR");
}

template<u32 count>
constexpr Semaphores<count>::Semaphores(Semaphores&& semaphores) noexcept {
    this->semaphores = std::move(semaphores.semaphores);
    this->p_device   = semaphores.p_device;

    semaphores.reset_items();
}

template<u32 count>
constexpr void Semaphores<count>::operator = (Semaphores&& semaphores) noexcept {
    this->semaphores = std::move(semaphores.semaphores);
    this->p_device   = semaphores.p_device;

    semaphores.reset_items();
}

template<u32 count>
Result Semaphores<count>::create(Device& device) {
    if constexpr (!unsafe_check) if (device.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SEMAPHORES-ARRAY", "TO FUNCTION \"create\" PASSED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    this->p_device = &device;

    VkSemaphoreCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    };

    for (auto& semaphore : this->semaphores) {
        Result result = vkCreateSemaphore(device, &create_info, nullptr, &semaphore);

        if constexpr (!unsafe_check) if (result.is_invalid()) {
            if constexpr (!unsafe_log) logger.warning("SEMAPHORES-ARRAY", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
            this->~Semaphores();
            return result;
        }
    }

    return Error::Success;
}

template<u32 count>
constexpr Semaphore Semaphores<count>::operator [] (u32 index) {
    if constexpr (!unsafe_check && !unsafe_log)
        if (index >= this->semaphores.size()) logger.warning("SEMAPHORES-ARRAY", "INDEX OUT OF BOUNCE [ INDEX: {}, SIZE: {} ]", index, this->semaphores.size());

    return { this->semaphores[index], this->get_device() };
}

template<>
class Semaphores<0> {
    std::vector<VkSemaphore> semaphores;
    Device*                  p_device = nullptr;
    public:
    Result create(Device&, u32 count);

    Semaphores() {}
    ~Semaphores();

    constexpr Semaphores(Semaphores&&)       noexcept;
    constexpr void operator = (Semaphores&&) noexcept;

    constexpr Semaphore operator [] (u32 index);

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->p_device == nullptr; }

    constexpr Device& get_device() { return *this->p_device; }

    constexpr void reset_items();
};

constexpr void Semaphores<0>::reset_items() {
    this->semaphores.clear();
    this->p_device = nullptr;
}

Semaphores<0>::~Semaphores() {
    if (this->is_valid()) {
        for (auto& semaphore : this->semaphores) if (semaphore != nullptr) vkDestroySemaphore(this->get_device(), semaphore, nullptr);

        this->reset_items();

    } else if constexpr (!unsafe_log) logger.warning("SEMAPHORES-VECTOR", "NON VALID OBJECT CALLED DESTRUCTOR");
}

constexpr Semaphores<0>::Semaphores(Semaphores&& semaphores) noexcept {
    this->semaphores = std::move(semaphores.semaphores);
    this->p_device   = semaphores.p_device;

    semaphores.reset_items();
}

constexpr void Semaphores<0>::operator = (Semaphores&& semaphores) noexcept {
    this->semaphores = std::move(semaphores.semaphores);
    this->p_device   = semaphores.p_device;

    semaphores.reset_items();
}

Result Semaphores<0>::create(Device& device, u32 count) {
    if constexpr (!unsafe_check) if (device.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("SEMAPHORES-VECTOR", "TO FUNCTION \"create\" PASSED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    this->semaphores.resize(count);
    this->p_device = &device;

    VkSemaphoreCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };

    for (auto& semaphore : this->semaphores) {
        Result result = vkCreateSemaphore(device, &create_info, nullptr, &semaphore);

        if constexpr (!unsafe_check) if (result.is_invalid()) {
            if constexpr (!unsafe_log) logger.warning("SEMAPHORES-VECTOR", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
            this->~Semaphores();
            return result;
        }
    }

    return Error::Success;
}

constexpr Semaphore Semaphores<0>::operator [] (u32 index) {
    if constexpr (!unsafe_check && !unsafe_log)
        if (index >= this->semaphores.size()) logger.warning("SEMAPHORES-VECTOR", "INDEX OUT OF BOUNCE [ INDEX: {}, SIZE: {} ]", index, this->semaphores.size());

    return { this->semaphores[index], this->get_device() };
}