#ifndef ORANGIXDM_AUTHCONTEXT_H
#define ORANGIXDM_AUTHCONTEXT_H

#include <QObject>
#include <QString>

namespace OrangixDM {

enum class AuthResult {
    Success,
    Failed,
    AccountLocked,
    Error
};

class AuthContext : public QObject
{
    Q_OBJECT

public:
    explicit AuthContext(QObject *parent = nullptr);

    void authenticate(const QString &username, const QString &password);
    QString lastError() const { return m_lastError; }

signals:
    void authenticationStarted();
    void authenticationFinished(AuthResult result);

private:
    bool pamAuthenticate(const QString &username, const QString &password);
    QString m_lastError;
};

} // namespace OrangixDM

#endif // ORANGIXDM_AUTHCONTEXT_H
