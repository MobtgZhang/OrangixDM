#include "AuthContext.h"
#include <QDebug>
#include <QThread>

// TODO: Integrate real PAM when building with libpam
// #include <security/pam_appl.h>

namespace OrangixDM {

AuthContext::AuthContext(QObject *parent)
    : QObject(parent)
{
}

void AuthContext::authenticate(const QString &username, const QString &password)
{
    emit authenticationStarted();

    qInfo() << "Authenticating user:" << username;

    bool success = pamAuthenticate(username, password);

    if (success) {
        emit authenticationFinished(AuthResult::Success);
    } else {
        emit authenticationFinished(AuthResult::Failed);
    }
}

bool AuthContext::pamAuthenticate(const QString &username, const QString &password)
{
    Q_UNUSED(password)

    if (username.isEmpty()) {
        m_lastError = "Username cannot be empty";
        return false;
    }

    // Stub: In production, this calls PAM via pam_start/pam_authenticate/pam_end
    // For development/testing, accept any non-empty password
    qWarning() << "PAM stub: accepting any non-empty credentials for development";
    return !password.isEmpty();
}

} // namespace OrangixDM
