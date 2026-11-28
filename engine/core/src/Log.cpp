#include <vox/core/Log.hpp>
#include <iostream>
#include <mutex>
#include <string_view>
namespace vox::core {
namespace {
std::mutex g_logMutex;
[[nodiscard]] constexpr std::string_view ToString(LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Info: return "INFO";
    case LogLevel::Warning: return "WARN";
    case LogLevel::Error: return "ERROR";
    }
    return "UNKNOWN";
}
}
void Log::Write(LogLevel level, std::string_view message) {
    const std::lock_guard lock{g_logMutex};
    auto& output = level == LogLevel::Error ? std::cerr : std::clog;
    output << "[Vox] [" << ToString(level) << "] " << message << '\n';
}
} // namespace vox::core
