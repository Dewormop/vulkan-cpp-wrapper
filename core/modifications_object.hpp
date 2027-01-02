bool Vulkan::ModificationsObject::add(const Modification& modification) {
    if (this->p_compare_modifications == nullptr) return false;

    if (this->p_compare_modifications->modifications.find(modification) == this->p_compare_modifications->modifications.end()) {
        logger.warning("{} : NOT PRESENT", "NAME: {}", object_name, modification);
        return false;

    } else this->modifications.insert(modification);

    return true;
}

bool Vulkan::ModificationsObject::add(const ModificationsObject& modifications) {
    bool is_successful = true;
    for (const auto& modification : modifications.modifications) is_successful &= this->add(modification);
    return is_successful;
}

constexpr void Vulkan::ModificationsObject::set_compare(const ModificationsObject& modifications) {
    this->p_compare_modifications = &modifications;
}

constexpr void Vulkan::ModificationsObject::reset() {
    this->modifications.clear();

    this->object_name             = {};
    this->p_compare_modifications = nullptr;
}