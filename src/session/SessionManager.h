#ifndef ORANGIXDM_SESSIONMANAGER_H
#define ORANGIXDM_SESSIONMANAGER_H

#include <QObject>
#include <QList>
#include <QString>

namespace OrangixDM {

struct SessionEntry {
    QString id;
    QString name;
    QString exec;
    QString type; // "wayland" or "x11"
};

class SessionManager : public QObject
{
    Q_OBJECT

public:
    explicit SessionManager(QObject *parent = nullptr);

    QList<SessionEntry> availableSessions() const { return m_sessions; }
    SessionEntry currentSession() const;
    void setCurrentSession(const QString &sessionId);

    bool startSession(const QString &username);

signals:
    void sessionStarted(const QString &sessionId);
    void sessionEnded();

private:
    void scanSessions();
    void scanDirectory(const QString &path, const QString &type);

    QList<SessionEntry> m_sessions;
    QString m_currentSessionId;
};

} // namespace OrangixDM

#endif // ORANGIXDM_SESSIONMANAGER_H
