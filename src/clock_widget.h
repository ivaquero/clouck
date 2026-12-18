#ifndef CLOCK_WIDGET_H
#define CLOCK_WIDGET_H

#include <QWidget>
#include <QColor>
#include <QPoint>
#include <QSize>
#include <QString>

class QAction;
class QContextMenuEvent;
class QLabel;
class QMenu;
class QMouseEvent;
class QShowEvent;
class QTimer;
class ConfigManager;

class ClockWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ClockWidget(QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void showEvent(QShowEvent *event) override;

private slots:
    void updateTime();
    void toggleAlwaysOnTop();
    void changeFontColor();
    void changeBackgroundColor();
    void changeFontSize();
    void changeTimeZone();
    void resetSettings();
    void quitApplication();

private:
    void setupUI();
    void createMenu();
    void applySettings();
    void saveSettings();
    void updateStyleSheet();
    bool isInResizeArea(const QPoint &pos) const;
    void positionAtBottomRight();

    QLabel *m_timeLabel = nullptr;
    QTimer *m_timer = nullptr;
    QMenu *m_contextMenu = nullptr;
    QAction *m_alwaysOnTopAction = nullptr;
    ConfigManager *m_configManager = nullptr;

    QPoint m_dragPosition;
    bool m_dragging = false;
    bool m_resizing = false;
    QPoint m_resizeStartPos;
    QSize m_resizeStartSize;

    QColor m_fontColor;
    QColor m_backgroundColor;
    int m_fontSize = 24;
    bool m_alwaysOnTop = true;
    QString m_timeZoneId; // empty = system local time
};

#endif // CLOCK_WIDGET_H
