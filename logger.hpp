#include <format>
#include <string_view>

namespace Socket {
    struct Logger {
        template<typename... Types>
        constexpr void info(std::string_view format, std::string_view parameters, Types&&...);

        template<typename... Types>
        constexpr void warning(std::string_view format, std::string_view parameters, Types&&...);

        template<typename... Types>
        constexpr void debug(std::string_view format, std::string_view parameters, Types&&...);
    };
};

template<typename... Types>
constexpr void Socket::Logger::info(std::string_view format_message, std::string_view parameters, Types&&... args) {
    if (!parameters.empty()) printf("%s\n", std::vformat(std::format("\033[34mINFO.\033[0m    {} [ {} ]", format_message, parameters), std::make_format_args(args...)).c_str());
    else                     printf("%s\n", std::vformat(std::format("\033[34mINFO.\033[0m    {}", format_message), std::make_format_args(args...)).c_str());
}

template<typename... Types>
constexpr void Socket::Logger::warning(std::string_view format_message, std::string_view parameters, Types&&... args) {
    if (!parameters.empty()) printf("%s\n", std::vformat(std::format("\033[93mWARNING.\033[0m {} [ {} ]", format_message, parameters), std::make_format_args(args...)).c_str());
    else                     printf("%s\n", std::vformat(std::format("\033[93mWARNING.\033[0m {}", format_message), std::make_format_args(args...)).c_str());
}

template<typename... Types>
constexpr void Socket::Logger::debug(std::string_view format_message, std::string_view parameters, Types&&... args) {
    if (!parameters.empty()) printf("%s\n", std::vformat(std::format("\033[90mDEBUG.\033[0m   {} [ {} ]", format_message, parameters), std::make_format_args(args...)).c_str());
    else                     printf("%s\n", std::vformat(std::format("\033[90mDEBUG.\033[0m   {}", format_message), std::make_format_args(args...)).c_str());
}