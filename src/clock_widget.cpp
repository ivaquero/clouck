#include "clock_widget.h"
#include "config_manager.h"
#include "window_helper.h"

#include <QAction>
#include <QApplication>
#include <QColorDialog>
#include <QContextMenuEvent>
#include <QDebug>
#include <QDateTime>
#include <QInputDialog>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QScreen>
#include <QShowEvent>
#include <QTimeZone>
#include <QTimer>
#include <QVBoxLayout>

ClockWidget::ClockWidget(QWidget *parent)
    : QWidget(parent), m_configManager(new ConfigManager(this))
{
    setupUI();
    createMenu();
    m_configManager->loadSettings();
    applySettings();

    Qt::WindowFlags flags = Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool;
#ifdef Q_OS_MAC
    flags |= Qt::WindowDoesNotAcceptFocus;
    setAttribute(Qt::WA_ShowWithoutActivating);
#endif
    setWindowFlags(flags);
    setAttribute(Qt::WA_TranslucentBackground);
    setMouseTracking(true);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &ClockWidget::updateTime);
    m_timer->start(1000);
    updateTime();
}

void ClockWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    // The native handle only exists once shown; platform flags set any earlier
    // are silently dropped when Qt recreates the window on setWindowFlags().
    if (m_alwaysOnTop)
        WindowHelper::setupAlwaysOnTopForFullscreen(this);
}

void ClockWidget::setupUI()
{
    m_timeLabel = new QLabel(this);
    m_timeLabel->setAlignment(Qt::AlignCenter);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(m_timeLabel);
    layout->setContentsMargins(10, 10, 10, 10);
    setMinimumSize(100, 50);
}

void ClockWidget::createMenu()
{
    m_contextMenu = new QMenu(this);

    m_alwaysOnTopAction = m_contextMenu->addAction(QStringLiteral("Always on Top"));
    m_alwaysOnTopAction->setCheckable(true);
    connect(m_alwaysOnTopAction, &QAction::triggered, this, &ClockWidget::toggleAlwaysOnTop);
    m_contextMenu->addSeparator();

    connect(m_contextMenu->addAction(QStringLiteral("Set Font Color")), &QAction::triggered,
            this, &ClockWidget::changeFontColor);
    connect(m_contextMenu->addAction(QStringLiteral("Set Background Color")), &QAction::triggered,
            this, &ClockWidget::changeBackgroundColor);
    connect(m_contextMenu->addAction(QStringLiteral("Set Font Size")), &QAction::triggered,
            this, &ClockWidget::changeFontSize);
    connect(m_contextMenu->addAction(QStringLiteral("Select Time Zone")), &QAction::triggered,
            this, &ClockWidget::changeTimeZone);
    m_contextMenu->addSeparator();

    connect(m_contextMenu->addAction(QStringLiteral("Reset Settings")), &QAction::triggered,
            this, &ClockWidget::resetSettings);
    connect(m_contextMenu->addAction(QStringLiteral("Quit")), &QAction::triggered,
            this, &ClockWidget::quitApplication);
}

void ClockWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    if (isInResizeArea(event->pos()))
    {
        m_resizing = true;
        m_resizeStartPos = event->globalPosition().toPoint();
        m_resizeStartSize = size();
    }
    else
    {
        m_dragging = true;
        m_dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
    }
}

void ClockWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_resizing && (event->buttons() & Qt::LeftButton))
    {
        const QPoint delta = event->globalPosition().toPoint() - m_resizeStartPos;
        resize(m_resizeStartSize + QSize(delta.x(), delta.y()));
        return;
    }
    if (m_dragging && (event->buttons() & Qt::LeftButton))
    {
        move(event->globalPosition().toPoint() - m_dragPosition);
        return;
    }
    setCursor(isInResizeArea(event->pos()) ? Qt::SizeFDiagCursor : Qt::ArrowCursor);
}

void ClockWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || (!m_resizing && !m_dragging))
        return;
    m_resizing = false;
    m_dragging = false;
    saveSettings();
}

void ClockWidget::contextMenuEvent(QContextMenuEvent *event)
{
    m_contextMenu->exec(event->globalPos());
}

void ClockWidget::updateTime()
{
    QDateTime now = QDateTime::currentDateTime();
    if (!m_timeZoneId.isEmpty())
    {
        const QTimeZone zone(m_timeZoneId.toUtf8());
        if (zone.isValid())
            now = now.toTimeZone(zone);
    }
    m_timeLabel->setText(now.time().toString(QStringLiteral("HH:mm:ss")));
}

void ClockWidget::toggleAlwaysOnTop()
{
    m_alwaysOnTop = !m_alwaysOnTop;
    auto flags = windowFlags();
    flags.setFlag(Qt::WindowStaysOnTopHint, m_alwaysOnTop);
    setWindowFlags(flags);
    show(); // showEvent re-applies the native flags on the recreated window
    saveSettings();
}

void ClockWidget::changeFontColor()
{
    const QColor color = QColorDialog::getColor(m_fontColor, this, QStringLiteral("Choose Font Color"));
    if (!color.isValid())
        return;
    m_fontColor = color;
    updateStyleSheet();
    saveSettings();
}

void ClockWidget::changeBackgroundColor()
{
    const QColor color = QColorDialog::getColor(m_backgroundColor, this,
                                                QStringLiteral("Choose Background Color"),
                                                QColorDialog::ShowAlphaChannel);
    if (!color.isValid())
        return;
    m_backgroundColor = color;
    updateStyleSheet();
    saveSettings();
}

void ClockWidget::changeFontSize()
{
    bool ok = false;
    const int size = QInputDialog::getInt(this, QStringLiteral("Set Font Size"),
                                          QStringLiteral("Font Size:"), m_fontSize, 8, 72, 1, &ok);
    if (!ok)
        return;
    m_fontSize = size;
    updateStyleSheet();
    saveSettings();
}

void ClockWidget::changeTimeZone()
{
    QStringList zones{QStringLiteral("Local Time")};
    const QList<QByteArray> ids = QTimeZone::availableTimeZoneIds();
    for (const QByteArray &id : ids)
        zones << QString::fromUtf8(id);

    const int current = zones.indexOf(m_timeZoneId.isEmpty() ? zones.first() : m_timeZoneId);
    bool ok = false;
    const QString selected = QInputDialog::getItem(this, QStringLiteral("Select Time Zone"),
                                                   QStringLiteral("Time Zone:"), zones,
                                                   qMax(0, current), false, &ok);
    if (!ok)
        return;
    m_timeZoneId = (selected == zones.first()) ? QString() : selected;
    updateTime();
    saveSettings();
}

void ClockWidget::resetSettings()
{
    const int answer = QMessageBox::question(
        this, QStringLiteral("Reset Settings"),
        QStringLiteral("Are you sure you want to reset all settings?"));
    if (answer != QMessageBox::Yes)
        return;

    m_configManager->resetToDefaults();
    applySettings();
    saveSettings();
}

void ClockWidget::quitApplication()
{
    qApp->quit();
}

bool ClockWidget::isInResizeArea(const QPoint &pos) const
{
    constexpr int grip = 10; // 5px border on each side, as before
    return QRect(rect().bottomRight() - QPoint(grip, grip), QSize(grip, grip)).contains(pos);
}

void ClockWidget::positionAtBottomRight()
{
    QScreen *screen = QApplication::primaryScreen();
    if (!screen)
    {
        move(100, 100);
        return;
    }
    const QRect area = screen->availableGeometry();
    constexpr int margin = 20;
    const QSize size = m_configManager->windowSize();
    move(area.right() - size.width() - margin, area.bottom() - size.height() - margin);
}

void ClockWidget::applySettings()
{
    m_fontColor = m_configManager->fontColor();
    m_backgroundColor = m_configManager->backgroundColor();
    m_fontSize = m_configManager->fontSize();
    m_alwaysOnTop = m_configManager->alwaysOnTop();
    m_timeZoneId = m_configManager->timeZoneId();
    m_alwaysOnTopAction->setChecked(m_alwaysOnTop);

    const QPoint saved = m_configManager->windowPosition();
    if (saved == QPoint(-1, -1))
    {
        positionAtBottomRight();
    }
    else
    {
        // A monitor may have been removed or the resolution changed since the
        // last run; never leave the window somewhere the user cannot reach.
        bool reachable = false;
        const QRect windowRect(saved, m_configManager->windowSize());
        const QList<QScreen *> screens = QApplication::screens();
        for (QScreen *screen : screens)
        {
            if (screen->availableGeometry().intersects(windowRect))
            {
                reachable = true;
                break;
            }
        }
        if (reachable)
            move(saved);
        else
            positionAtBottomRight();
    }
    resize(m_configManager->windowSize());
    updateStyleSheet();
}

void ClockWidget::saveSettings()
{
    m_configManager->setFontColor(m_fontColor);
    m_configManager->setBackgroundColor(m_backgroundColor);
    m_configManager->setFontSize(m_fontSize);
    m_configManager->setAlwaysOnTop(m_alwaysOnTop);
    m_configManager->setTimeZoneId(m_timeZoneId);
    m_configManager->setWindowPosition(pos());
    m_configManager->setWindowSize(size());
    if (!m_configManager->saveSettings())
        qWarning() << "Failed to save settings";
}

void ClockWidget::updateStyleSheet()
{
    const QString style = QStringLiteral(
        "QLabel { color: %1; font-size: %2pt; font-weight: bold; "
        "background-color: %3; border-radius: 10px; padding: 5px; }");
    m_timeLabel->setStyleSheet(style.arg(m_fontColor.name(),
                                         QString::number(m_fontSize),
                                         m_backgroundColor.name(QColor::HexArgb)));
}
