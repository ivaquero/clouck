#ifndef WINDOW_HELPER_WINDOWS_H
#define WINDOW_HELPER_WINDOWS_H

#include <QWidget>

#ifdef Q_OS_WIN
class WindowHelperWindows
{
public:
    static void setupAlwaysOnTopForFullscreen(QWidget *widget);
};
#endif

#endif // WINDOW_HELPER_WINDOWS_H
