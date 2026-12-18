#include "window_helper_linux.h"

#ifdef Q_OS_LINUX

#include <QGuiApplication>
#include <X11/Xatom.h>
#include <X11/Xlib.h>

void WindowHelperLinux::setupAlwaysOnTopForFullscreen(QWidget *widget)
{
    if (!widget)
        return;

    // Wayland has no X11 display; Qt's own window flags still apply there.
    auto *x11App = qApp->nativeInterface<QNativeInterface::QX11Application>();
    if (!x11App || !x11App->display())
        return;

    Display *display = x11App->display();
    const WId windowId = widget->winId();
    if (!windowId)
        return;

    const Atom windowType = XInternAtom(display, "_NET_WM_WINDOW_TYPE", False);
    const Atom utility = XInternAtom(display, "_NET_WM_WINDOW_TYPE_UTILITY", False);
    XChangeProperty(display, windowId, windowType, XA_ATOM, 32, PropModeReplace,
                    reinterpret_cast<const unsigned char *>(&utility), 1);

    // One write instead of three: the old code replaced _NET_WM_STATE with
    // ABOVE, then appended STICKY and the two skip flags in separate calls.
    const Atom wmState = XInternAtom(display, "_NET_WM_STATE", False);
    const Atom states[] = {
        XInternAtom(display, "_NET_WM_STATE_ABOVE", False),
        XInternAtom(display, "_NET_WM_STATE_STICKY", False),
        XInternAtom(display, "_NET_WM_STATE_SKIP_TASKBAR", False),
        XInternAtom(display, "_NET_WM_STATE_SKIP_PAGER", False)
    };
    XChangeProperty(display, windowId, wmState, XA_ATOM, 32, PropModeReplace,
                    reinterpret_cast<const unsigned char *>(states), 4);
    XFlush(display);
}

#endif // Q_OS_LINUX
