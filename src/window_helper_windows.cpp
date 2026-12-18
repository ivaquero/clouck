#include "window_helper_windows.h"

#ifdef Q_OS_WIN

#include <QWindow>
#include <qt_windows.h>

void WindowHelperWindows::setupAlwaysOnTopForFullscreen(QWidget *widget)
{
    if (!widget)
        return;

    QWindow *window = widget->windowHandle();
    if (!window)
        return;
    const HWND hwnd = reinterpret_cast<HWND>(window->winId());
    if (!hwnd)
        return;

    // HWND_TOPMOST already applies WS_EX_TOPMOST, so only the "no taskbar /
    // no activate" bits need a separate write.
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    SetWindowLongPtr(hwnd, GWL_EXSTYLE,
                     GetWindowLongPtr(hwnd, GWL_EXSTYLE) |
                         WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE);
}

#endif // Q_OS_WIN
