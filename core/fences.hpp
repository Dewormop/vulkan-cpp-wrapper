class Fence {
    template<u32 count>
    friend struct Fences;

    VkFence* p_fence  = nullptr;
    Device*  p_device = nullptr;
    public:
    constexpr Fence(VkFence&, Device&);

    inline Result is_signaled();

    constexpr VkFence* get_data() { return this->p_fence; }
    constexpr operator VkFence()  { return *this->p_fence; }

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->p_fence == nullptr || this->p_device == nullptr; }

    constexpr Device& get_device() { return *this->p_device; }
};

constexpr Fence::Fence(VkFence& fence, Device& device) {
    this->p_fence  = &fence;
    this->p_device = &device;
}

inline Result Fence::is_signaled() {
    if constexpr (!unsafe_check) if (this->is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("FENCE", "FUNCTION \"is_signaled\" WAS CALLED BY INVALID FENCE");
        return Error::InvalidFence;
    }

    if constexpr (!unsafe_check) if (this->p_device == nullptr) {
        if constexpr (!unsafe_log) logger.warning("FENCE", "IN FUNCTION \"is_signaled\" WAS USED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    Result result = vkGetFenceStatus(this->get_device(), *this->p_fence);

    if (result.is_invalid()) return result;

    result = vkResetFences(this->get_device(), 1, this->p_fence);

    if constexpr (!unsafe_check && !unsafe_log)
        if (result.is_invalid()) logger.warning("FENCE", "IN FUNCTION \"is_signaled\" FAILED TO RESET FENCE [ ERROR: {} ]", result.get_name());

    return result;
}

Result Queue::submit(const std::vector<VkSubmitInfo2>& submit_info, Fence fence) {
    if constexpr (!unsafe_check) if (fence.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("QUEUE", "TO FUNCTION \"submit\" WAS PASSED INVALID FENCE");
        return Error::InvalidFence;
    }

    Result result = vkQueueSubmit2(this->handle, static_cast<u32>(submit_info.size()), submit_info.data(), fence);

    if constexpr (!unsafe_check) if (result.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("QUEUE", "FAILED TO SUBMIT INFO [ ERROR: {} ]", result.get_name());
        return result;
    }

    return Error::Success;
}

template<u32 count>
class Fences {
    std::array<VkFence, count> fences {};
    Device*                    p_device = nullptr;
    public:
    Result create(Device&);

    constexpr Fences() {}
    ~Fences();

    constexpr Fences(Fences&&)           noexcept;
    constexpr void operator = (Fences&&) noexcept;

    constexpr Fence operator [] (u32 index);

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->p_device == nullptr; }

    constexpr Device& get_device() { return *this->p_device; }

    constexpr void reset_items();
};

template<u32 count>
constexpr void Fences<count>::reset_items() {
    this->fences.fill({});
    this->p_device = nullptr;
}

template<u32 count>
Fences<count>::~Fences() {
    if (this->is_valid()) {
        for (auto& fence : this->fences) if (fence != nullptr) vkDestroyFence(this->get_device(), fence, nullptr);

        this->reset_items();

    } else if constexpr (!unsafe_log) logger.warning("FENCES-ARRAY", "NON-VALID OBJECT CALLED DESTRUCTOR");
}

template<u32 count>
constexpr Fences<count>::Fences(Fences&& fences) noexcept {
    this->fences   = std::move(fences.fences);
    this->p_device = fences.p_device;

    fences.reset_items();
}

template<u32 count>
constexpr void Fences<count>::operator = (Fences&& fences) noexcept {
    this->fences   = std::move(fences.fences);
    this->p_device = fences.p_device;

    fences.reset_items();
}

template<u32 count>
Result Fences<count>::create(Device& device) {
    if constexpr (!unsafe_check) if (device.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("FENCES-ARRAY", "TO FUNCTION \"create\" PASSED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    this->p_device = &device;

    VkFenceCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT
    };

    for (auto& fence : this->fences) {
        Result result = vkCreateFence(device, &create_info, nullptr, &fence);

        if constexpr (!unsafe_check) if (result.is_invalid()) {
            if constexpr (!unsafe_log) logger.warning("FENCES-ARRAY", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
            this->~Fences();
            return result;
        }
    }

    return Error::Success;
}

template<u32 count>
constexpr Fence Fences<count>::operator [] (u32 index) {
    if constexpr (!unsafe_check && !unsafe_log)
        if (index >= this->fences.size()) logger.warning("FENCES-ARRAY", "INDEX OUT OF BOUNCE [ INDEX: {}, SIZE: {} ]", index, this->fences.size());

    return { this->fences[index], this->get_device() };
}

template<>
class Fences<0> {
    std::vector<VkFence> fences;
    Device*              p_device = nullptr;
    public:
    Result create(Device&, u32 count);

    constexpr Fences() {}
    ~Fences();

    constexpr Fences(Fences&&)           noexcept;
    constexpr void operator = (Fences&&) noexcept;

    constexpr Fence operator [] (u32 index);

    constexpr bool is_valid()   const { return !this->is_invalid(); }
    constexpr bool is_invalid() const { return this->p_device == nullptr; }

    constexpr Device& get_device() { return *this->p_device; }

    constexpr void reset_items();
};

constexpr void Fences<0>::reset_items() {
    this->fences.clear();
    this->p_device = nullptr;
}

Fences<0>::~Fences() {
    if (this->is_valid()) {
        for (auto& fence : this->fences) if (fence != nullptr) vkDestroyFence(this->get_device(), fence, nullptr);

        this->reset_items();

    } else logger.warning("FENCES-VECTOR", "NON VALID OBJECT CALLED DESTRUCTOR");
}

constexpr Fences<0>::Fences(Fences&& fences) noexcept {
    this->fences   = std::move(fences.fences);
    this->p_device = fences.p_device;

    fences.reset_items();
}

constexpr void Fences<0>::operator = (Fences&& fences) noexcept {
    this->fences   = std::move(fences.fences);
    this->p_device = fences.p_device;

    fences.reset_items();
}

Result Fences<0>::create(Device& device, u32 count) {
    if constexpr (!unsafe_check) if (device.is_invalid()) {
        if constexpr (!unsafe_log) logger.warning("FENCES-VECTOR", "TO FUNCTION \"create\" PASSED INVALID DEVICE");
        return Error::InvalidDevice;
    }

    this->fences.resize(count);
    this->p_device = &device;

    VkFenceCreateInfo create_info {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .flags = VK_FENCE_CREATE_SIGNALED_BIT
    };

    for (auto& fence : this->fences) {
        Result result = vkCreateFence(device, &create_info, nullptr, &fence);

        if constexpr (!unsafe_check) if (result.is_invalid()) {
            if constexpr (!unsafe_log) logger.warning("FENCES-VECTOR", "FAILED TO CREATE [ ERROR: {} ]", result.get_name());
            this->~Fences();
            return result;
        }
    }

    return Error::Success;
}

constexpr Fence Fences<0>::operator [] (u32 index) {
    if constexpr (!unsafe_check && !unsafe_log)
        if (index >= this->fences.size()) logger.warning("FENCES-VECTOR", "INDEX OUT OF BOUNCE [ INDEX: {}, SIZE: {} ]", index, this->fences.size());

    return { this->fences[index], this->get_device() };
}