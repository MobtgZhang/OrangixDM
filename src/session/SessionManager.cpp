#include "SessionManager.h"
#include <QDir>
#include <QSettings>
#include <QProcess>
#include <QDebug>

namespace OrangixDM {

SessionManager::SessionManager(QObject *parent)
    : QObject(parent)
{
    scanSessions();
    if (!m_sessions.isEmpty())
        m_currentSessionId = m_sessions.first().id;
}

SessionEntry SessionManager::currentSession() const
{
    for (const auto &s : m_sessions) {
        if (s.id == m_currentSessionId)
            return s;
    }
    return {};
}

void SessionManager::setCurrentSession(const QString &sessionId)
{
    m_currentSessionId = sessionId;
}

bool SessionManager::startSession(const QString &username)
{
    SessionEntry session = currentSession();
    if (session.exec.isEmpty()) {
        qWarning() << "No session selected";
        return false;
    }

    qInfo() << "Starting session:" << session.name
            << "(" << session.type << ") for user:" << username;

    // In production: use systemd-logind or direct process management
    // For now, just launch the session command
    emit sessionStarted(session.id);
    return true;
}

void SessionManager::scanSessions()
{
    m_sessions.clear();

    scanDirectory("/usr/share/wayland-sessions", "wayland");
    scanDirectory("/usr/share/xsessions", "x11");

    // Always add Orangix Desktop as an option
    bool hasOrangix = false;
    for (const auto &s : m_sessions) {
        if (s.id == "orangix-desktop") {
            hasOrangix = true;
            break;
        }
    }

    if (!hasOrangix) {
        SessionEntry orangix;
        orangix.id = "orangix-desktop";
        orangix.name = "Orangix Desktop";
        orangix.exec = "orangix-desktop --wayland";
        orangix.type = "wayland";
        m_sessions.prepend(orangix);
    }

    qInfo() << "Found" << m_sessions.size() << "sessions";
}

void SessionManager::scanDirectory(const QString &path, const QString &type)
{
    QDir dir(path);
    if (!dir.exists())
        return;

    const QStringList files = dir.entryList({"*.desktop"}, QDir::Files);
    for (const QString &file : files) {
        QSettings desktop(dir.filePath(file), QSettings::IniFormat);
        desktop.beginGroup("Desktop Entry");

        SessionEntry entry;
        entry.id = QFileInfo(file).baseName();
        entry.name = desktop.value("Name").toString();
        entry.exec = desktop.value("Exec").toString();
        entry.type = type;

        if (!entry.name.isEmpty() && !entry.exec.isEmpty())
            m_sessions.append(entry);
    }
}

} // namespace OrangixDM
