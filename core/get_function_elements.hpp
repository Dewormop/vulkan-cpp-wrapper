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

    template<typename TargetType, typename Type, typename... Types>
    static constexpr bool is_included();

    template<Usage::Value usage, typename Element, typename Function, typename... Types>
    static Elements<Element> function(Function&&, Types&&...);

    private:
    template<u32 MaxSize, typename RequiredType, typename Type, typename... Types>
    static constexpr void get_arg(RequiredType&, const Type&, const Types&...);

    template<bool is_with_check, u32 MaxSize, u32 Offset, typename Function, typename Type, typename... Types>
    static void call_function(Result&, Function&&, Type&&, Types&&...);

    template<typename Type, typename... Types>
    static constexpr u32 get_offset();
};

template<GetElements::Usage::Value usage, typename Element, typename Function, typename... Types>
GetElements::Elements<Element> GetElements::function(Function&& function, Types&&... args) {
    constexpr bool is_with_check              = usage & Usage::WithCheck;
    constexpr bool is_requires_structure_type = usage & Usage::RequiredStructureType;

    constexpr u32 offset = get_offset<Types...>();

    VkStructureType structure_type;

    if constexpr (is_requires_structure_type) {
        if constexpr (sizeof...(Types) == 0) return { .result = Error::NoTargetArguments };

        GetElements::get_arg<sizeof...(Types) - 1, VkStructureType>(structure_type, args...);
    }

    u32 elements_count;

    Result result = Error::Success;

    GetElements::call_function<is_with_check, sizeof...(Types) + 1, offset>(result, function, args..., &elements_count, nullptr);

    if constexpr (is_with_check)
        if (result.is_invalid()) return { .result = result };

    std::vector<Element> elements(elements_count);

    if constexpr (is_requires_structure_type)
        for (Element& element : elements) element.sType = structure_type;

    GetElements::call_function<is_with_check, sizeof...(Types) + 1, offset>(result, function, args..., &elements_count, elements.data());

    if constexpr (is_with_check)
        if (result.is_invalid()) return { .result = result };

    return {
        .result   = Error::Success,
        .elements = elements
    };
}

template<u32 MaxSize, typename RequiredType, typename Type, typename... Types>
constexpr void GetElements::get_arg(RequiredType& required_arg, const Type& arg, const Types&... args) {
    if constexpr (std::is_same_v<RequiredType, Type>) {
        required_arg = arg;

    } else if constexpr (sizeof...(Types) > 0) get_arg<MaxSize, RequiredType>(required_arg, args...);
}

template<bool is_with_check, u32 MaxSize, u32 Offset, typename Function, typename Type, typename... Types>
void GetElements::call_function(Result& result, Function&& function, Type&& arg, Types&&... args) {
    if constexpr (MaxSize - sizeof...(Types) == Offset) {
        if constexpr (is_with_check) result = function(arg, args...);
        else                                  function(arg, args...);

    } else if constexpr (sizeof...(Types) > 0) call_function<is_with_check, MaxSize, Offset>(result, function, args...);
}

template<typename Type, typename... Types>
constexpr u32 GetElements::get_offset() {
    if constexpr (sizeof...(Types) > 0) return GetElements::is_included<Type, VkStructureType>() + get_offset<Types...>();
    else return GetElements::is_included<Type, VkStructureType>();
}

template<typename TargetType, typename Type, typename... Types>
constexpr bool GetElements::is_included() {
    if constexpr (std::is_same<TargetType, Type>::value) return true;
    else {
        if constexpr (sizeof...(Types) > 0) return is_included<TargetType, Types...>();
        else return false;
    }
}