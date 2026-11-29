#include <vox/platform/Window.hpp>
#include <vox/core/Log.hpp>
#include <string>

namespace vox::platform {
namespace { constexpr wchar_t kWindowClassName[] = L"VoxEngineWindowClass"; }

Window::~Window() {
    if (m_handle != nullptr && IsWindow(m_handle)) DestroyWindow(m_handle);
}

bool Window::Create(std::wstring_view title, int width, int height) {
    if (m_handle != nullptr || width <= 0 || height <= 0) return false;

    const HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = &Window::WindowProcedure;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kWindowClassName;

    if (RegisterClassExW(&wc) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        vox::core::Log::Write(vox::core::LogLevel::Error, "RegisterClassExW failed.");
        return false;
    }

    RECT bounds{0, 0, width, height};
    if (!AdjustWindowRectEx(&bounds, WS_OVERLAPPEDWINDOW, FALSE, 0)) return false;

    const std::wstring ownedTitle{title};
    m_handle = CreateWindowExW(0, kWindowClassName, ownedTitle.c_str(), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, bounds.right - bounds.left, bounds.bottom - bounds.top,
        nullptr, nullptr, instance, this);

    if (m_handle == nullptr) {
        vox::core::Log::Write(vox::core::LogLevel::Error, "CreateWindowExW failed.");
        return false;
    }

    ShowWindow(m_handle, SW_SHOW);
    UpdateWindow(m_handle);
    m_isOpen = true;
    vox::core::Log::Write(vox::core::LogLevel::Info, "Win32 window created.");
    return true;
}

bool Window::ProcessMessages() {
    MSG message{};
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) {
            m_isOpen = false;
            return false;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return m_isOpen;
}

LRESULT CALLBACK Window::WindowProcedure(HWND handle, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* window = reinterpret_cast<Window*>(GetWindowLongPtrW(handle, GWLP_USERDATA));

    if (message == WM_NCCREATE) {
        const auto* info = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        window = static_cast<Window*>(info->lpCreateParams);
        SetWindowLongPtrW(handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
    }

    if (window != nullptr && message == WM_CLOSE) {
        DestroyWindow(handle);
        return 0;
    }

    if (window != nullptr && message == WM_DESTROY) {
        window->m_handle = nullptr;
        window->m_isOpen = false;
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(handle, message, wParam, lParam);
}

} // namespace vox::platform
