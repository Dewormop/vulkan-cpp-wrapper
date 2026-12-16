struct Logger {
    template<typename... Types>
    constexpr void info(std::string_view type, std::string_view format, Types&&...);

    template<typename... Types>
    constexpr void warning(std::string_view type, std::string_view format, Types&&...);
};

template<typename... Types>
constexpr void Logger::info(std::string_view type, std::string_view format, Types&&... args) {
    printf("%s", std::vformat(std::format("INFO. {} : {}\n", type, format), std::make_format_args(args...)).c_str());
}

template<typename... Types>
constexpr void Logger::warning(std::string_view type, std::string_view format, Types&&... args) {
    printf("%s", std::vformat(std::format("WARNING. {} : {}\n", type, format), std::make_format_args(args...)).c_str());
}