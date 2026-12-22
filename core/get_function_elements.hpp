template<Vulkan::GetElements::Usage::Value usage, typename Element, typename Function, typename... Types>
Vulkan::GetElements::Elements<Element> Vulkan::GetElements::function(Function&& function, Types&&... args) {
    constexpr bool is_with_check              = usage & Usage::WithCheck;
    constexpr bool is_requires_structure_type = usage & Usage::RequiredStructureType;

    constexpr u32 offset = get_offset<Types...>();

    VkStructureType structure_type = {};

    u32 elements_count;

    Result result = Error::Success;

    Vulkan::GetElements::call_function<is_with_check, sizeof...(Types) + 1, offset>(result, function, args..., &elements_count, nullptr);

    if constexpr (is_with_check)
        if (result.is_invalid()) return { .result = result };

    std::vector<Element> elements(elements_count);

    if constexpr (is_requires_structure_type) {
        VkStructureType structure_type = VK_STRUCTURE_TYPE_MAX_ENUM;
        Vulkan::GetElements::get_arg<sizeof...(Types) - 1, VkStructureType>(structure_type, args...);

        if (structure_type == VK_STRUCTURE_TYPE_MAX_ENUM) {
            logger.warning("GET ELEMENTS FUNCTION : NO STRUCTURE TYPE PASSED BUT REQUIRED", "");
            return { .result = Error::InvalidParameter };
        }

        for (Element& element : elements) element.sType = structure_type;
    }

    Vulkan::GetElements::call_function<is_with_check, sizeof...(Types) + 1, offset>(result, function, args..., &elements_count, elements.data());

    if constexpr (is_with_check)
        if (result.is_invalid()) return { .result = result };

    return {
        .result   = Error::Success,
        .elements = elements
    };
}

template<Vulkan::u32 MaxSize, typename RequiredType, typename Type, typename... Types>
constexpr void Vulkan::GetElements::get_arg(RequiredType& required_arg, const Type& arg, const Types&... args) {
    if constexpr (std::is_same_v<RequiredType, Type>) {
        required_arg = arg;

    } else if constexpr (sizeof...(Types) > 0) get_arg<MaxSize, RequiredType>(required_arg, args...);
}

template<bool is_with_check, Vulkan::u32 MaxSize, Vulkan::u32 Offset, typename Function, typename Type, typename... Types>
void Vulkan::GetElements::call_function(Result& result, Function&& function, Type&& arg, Types&&... args) {
    if constexpr (MaxSize - sizeof...(Types) == Offset) {
        if constexpr (is_with_check) result = function(arg, args...);
        else                                  function(arg, args...);

    } else if constexpr (sizeof...(Types) > 0) call_function<is_with_check, MaxSize, Offset>(result, function, args...);
}

template<typename Type, typename... Types>
constexpr Vulkan::u32 Vulkan::GetElements::get_offset_prototype() {
    if constexpr (sizeof...(Types) > 0) return is_included<Type>() + get_offset<Types...>();
    else                                return is_included<Type>();
}

template<typename... Types>
constexpr Vulkan::u32 Vulkan::GetElements::get_offset() {
    if constexpr (sizeof...(Types) == 0) return 0;
    else                                 return get_offset_prototype<Types...>();
}
