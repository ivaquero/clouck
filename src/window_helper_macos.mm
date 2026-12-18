#import "window_helper_macos.h"
#import <QWidget>

#ifdef Q_OS_MAC

#import <AppKit/AppKit.h>

void MacOSWindowHelper::setupAlwaysOnTopForFullscreen(QWidget *widget)
{
    if (!widget)
        return;

    NSView *view = reinterpret_cast<NSView *>(widget->winId());
    NSWindow *window = [view window];
    if (!window)
        return;

    // A very high level is required to stay above fullscreen apps. A second
    // setLevel with kCGFloatingWindowLevelKey used to undo this.
    [window setLevel:NSScreenSaverWindowLevel - 1];
    [window setCollectionBehavior:NSWindowCollectionBehaviorCanJoinAllSpaces |
                                  NSWindowCollectionBehaviorFullScreenAuxiliary |
                                  NSWindowCollectionBehaviorStationary];
    [window setHidesOnDeactivate:NO];
}

#endif // Q_OS_MAC
