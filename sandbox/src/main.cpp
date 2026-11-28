#include <vox/core/Log.hpp>
#include <vox/platform/Time.h>
#include <vox/platform/Window.hpp>
int main() {
    using vox::core::Log;
    using vox::core::LogLevel;
    Log::Write(LogLevel::Info, "Vox Engine Foundation v0.1 starting.");
    const double startTime = vox_time_now_seconds();
    vox::platform::Window window;
    if (!window.Create(L"Vox Engine | Foundation v0.1", 1280, 720)) {
        Log::Write(LogLevel::Error, "Failed to create application window.");
        return 1;
    }
    Log::Write(LogLevel::Info, "Application message loop started.");
    while (window.ProcessMessages()) { /* Frame loop will be added with the renderer. */ }
    const double endTime = vox_time_now_seconds();
    if (endTime >= startTime) Log::Write(LogLevel::Info, "Application shutdown complete.");
    return 0;
}
