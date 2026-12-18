#include "config_manager.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTimeZone>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>

namespace {

// A relative name used to land in whatever directory launched the app (often "/"
// on macOS, which is not writable). Keep an absolute filename usable for tests.
QString configPath(const QString &filename)
{
    if (QFileInfo(filename).isAbsolute())
        return filename;

    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (dir.isEmpty())
        return filename;

    QDir().mkpath(dir);
    return QDir(dir).filePath(filename);
}

QList<int> parsePair(const QString &text)
{
    QList<int> values;
    for (const QString &part : text.split(',')) {
        bool ok = false;
        const int value = part.trimmed().toInt(&ok);
        if (!ok)
            return {};
        values << value;
    }
    return values;
}

} // namespace

ConfigManager::ConfigManager(QObject *parent)
    : QObject(parent)
{
    setDefaultValues();
}

bool ConfigManager::loadSettings(const QString &filename)
{
    QFile file(configPath(filename));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QXmlStreamReader reader(&file);
    if (!reader.readNextStartElement() ||
        reader.name().toString() != QStringLiteral("ClouckConfig"))
        return false;

    while (reader.readNextStartElement()) {
        const QString name = reader.name().toString();
        const QString text = reader.readElementText();

        if (name == QStringLiteral("FontColor")) {
            const QColor color(text);
            if (color.isValid())
                m_fontColor = color;
        } else if (name == QStringLiteral("BackgroundColor")) {
            const QColor color(text);
            if (color.isValid())
                m_backgroundColor = color;
        } else if (name == QStringLiteral("FontSize")) {
            bool ok = false;
            const int size = text.toInt(&ok);
            if (ok)
                m_fontSize = qBound(8, size, 72);
        } else if (name == QStringLiteral("AlwaysOnTop")) {
            m_alwaysOnTop = text.compare(QStringLiteral("true"), Qt::CaseInsensitive) == 0;
        } else if (name == QStringLiteral("WindowPosition")) {
            const QList<int> point = parsePair(text);
            if (point.size() == 2)
                m_windowPosition = QPoint(point[0], point[1]);
        } else if (name == QStringLiteral("WindowSize")) {
            const QList<int> dims = parsePair(text);
            if (dims.size() == 2)
                m_windowSize = QSize(dims[0], dims[1]).expandedTo(QSize(100, 50));
        } else if (name == QStringLiteral("TimeZone")) {
            m_timeZoneId = QTimeZone(text.toUtf8()).isValid() ? text : QString();
        }
    }

    if (reader.hasError()) {
        qWarning() << "Error reading config:" << reader.errorString();
        return false;
    }
    return true;
}

bool ConfigManager::saveSettings(const QString &filename)
{
    QFile file(configPath(filename));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot write config:" << file.errorString();
        return false;
    }

    QXmlStreamWriter writer(&file);
    writer.setAutoFormatting(true);
    writer.writeStartDocument();
    writer.writeStartElement(QStringLiteral("ClouckConfig"));
    writer.writeTextElement(QStringLiteral("FontColor"), m_fontColor.name(QColor::HexArgb));
    writer.writeTextElement(QStringLiteral("BackgroundColor"), m_backgroundColor.name(QColor::HexArgb));
    writer.writeTextElement(QStringLiteral("FontSize"), QString::number(m_fontSize));
    writer.writeTextElement(QStringLiteral("AlwaysOnTop"), m_alwaysOnTop ? QStringLiteral("true") : QStringLiteral("false"));
    writer.writeTextElement(QStringLiteral("WindowPosition"),
                            QStringLiteral("%1,%2").arg(m_windowPosition.x()).arg(m_windowPosition.y()));
    writer.writeTextElement(QStringLiteral("WindowSize"),
                            QStringLiteral("%1,%2").arg(m_windowSize.width()).arg(m_windowSize.height()));
    writer.writeTextElement(QStringLiteral("TimeZone"), m_timeZoneId);
    writer.writeEndElement();
    writer.writeEndDocument();
    return true;
}

void ConfigManager::resetToDefaults()
{
    setDefaultValues();
}

void ConfigManager::setDefaultValues()
{
    m_fontColor = QColor(255, 255, 255);
    m_backgroundColor = QColor(0, 0, 0, 150);
    m_fontSize = 24;
    m_alwaysOnTop = true;
    m_windowPosition = QPoint(-1, -1); // means "not placed yet"
    m_windowSize = QSize(200, 80);
    m_timeZoneId.clear();
}
