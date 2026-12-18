#include "window_helper.h"

#ifdef Q_OS_MAC
#include "window_helper_macos.h"
#elif defined(Q_OS_WIN)
#include "window_helper_windows.h"
#elif defined(Q_OS_LINUX)
#include "window_helper_linux.h"
#endif

void WindowHelper::setupAlwaysOnTopForFullscreen(QWidget *widget)
{
    if (!widget)
        return;

#ifdef Q_OS_MAC
    MacOSWindowHelper::setupAlwaysOnTopForFullscreen(widget);
#elif defined(Q_OS_WIN)
    WindowHelperWindows::setupAlwaysOnTopForFullscreen(widget);
#elif defined(Q_OS_LINUX)
    WindowHelperLinux::setupAlwaysOnTopForFullscreen(widget);
#endif
}
