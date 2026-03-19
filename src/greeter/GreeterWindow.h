#ifndef ORANGIXDM_GREETERWINDOW_H
#define ORANGIXDM_GREETERWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QComboBox>
#include <QPropertyAnimation>

#include "UserCard.h"
#include "LoginForm.h"
#include "../auth/AuthContext.h"
#include "../session/SessionManager.h"

namespace OrangixDM {

class GreeterWindow : public QWidget
{
    Q_OBJECT

public:
    explicit GreeterWindow(AuthContext *auth, SessionManager *sessions,
                           QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onLoginRequested(const QString &password);
    void onAuthResult(AuthResult result);
    void onUserSelected();

private:
    void setupUI();
    void loadUsers();
    void loadBackground();
    void drawGlassCard(QPainter &painter, const QRect &rect);
    void positionElements();

    AuthContext *m_auth = nullptr;
    SessionManager *m_sessions = nullptr;

    QPixmap m_background;
    QPixmap m_blurredBg;

    QList<UserCard *> m_userCards;
    LoginForm *m_loginForm = nullptr;
    QLabel *m_clockLabel = nullptr;
    QComboBox *m_sessionCombo = nullptr;
    QPushButton *m_powerBtn = nullptr;

    QString m_selectedUser;

    static constexpr int CardWidth = 360;
    static constexpr int CardRadius = 20;
};

} // namespace OrangixDM

#endif // ORANGIXDM_GREETERWINDOW_H
