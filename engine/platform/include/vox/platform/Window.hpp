#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <string_view>
namespace vox::platform {
class Window final {
public:
    Window() = default;
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;
    [[nodiscard]] bool Create(std::wstring_view title, int width, int height);
    [[nodiscard]] bool ProcessMessages();
    [[nodiscard]] bool IsOpen() const noexcept { return m_isOpen; }
    [[nodiscard]] HWND NativeHandle() const noexcept { return m_handle; }
private:
    static LRESULT CALLBACK WindowProcedure(HWND handle, UINT message, WPARAM wParam, LPARAM lParam);
    HWND m_handle{nullptr};
    bool m_isOpen{false};
};
} // namespace vox::platform
