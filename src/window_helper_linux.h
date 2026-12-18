#ifndef WINDOW_HELPER_LINUX_H
#define WINDOW_HELPER_LINUX_H

#include <QWidget>

class WindowHelperLinux
{
public:
    static void setupAlwaysOnTopForFullscreen(QWidget *widget);
};

#endif // WINDOW_HELPER_LINUX_H
