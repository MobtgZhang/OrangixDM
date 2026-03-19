#ifndef ORANGIXDM_LOGINFORM_H
#define ORANGIXDM_LOGINFORM_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QPropertyAnimation>

namespace OrangixDM {

class LoginForm : public QWidget
{
    Q_OBJECT

public:
    explicit LoginForm(QWidget *parent = nullptr);

    QString password() const;
    void clear();
    void showError(const QString &message);
    void setFocusOnPassword();

signals:
    void loginRequested(const QString &password);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    void shakeAnimation();

    QLineEdit *m_passwordInput = nullptr;
    QPushButton *m_loginButton = nullptr;
    QLabel *m_errorLabel = nullptr;
    QPropertyAnimation *m_shakeAnim = nullptr;
};

} // namespace OrangixDM

#endif // ORANGIXDM_LOGINFORM_H
