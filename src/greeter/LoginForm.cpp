#include "LoginForm.h"

#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>
#include <QKeyEvent>

namespace OrangixDM {

LoginForm::LoginForm(QWidget *parent)
    : QWidget(parent)
{
    setFixedWidth(300);
    setupUI();
}

void LoginForm::setupUI()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);
    layout->setAlignment(Qt::AlignCenter);

    // Password input
    m_passwordInput = new QLineEdit(this);
    m_passwordInput->setEchoMode(QLineEdit::Password);
    m_passwordInput->setPlaceholderText("Enter Password");
    m_passwordInput->setFixedHeight(40);
    m_passwordInput->setStyleSheet(
        "QLineEdit {"
        "  background: rgba(255,255,255,0.1);"
        "  border: 2px solid rgba(255,255,255,0.15);"
        "  border-radius: 20px;"
        "  color: white;"
        "  padding: 0 16px;"
        "  font-size: 14px;"
        "  selection-background-color: rgba(255,140,66,0.4);"
        "}"
        "QLineEdit:focus {"
        "  border: 2px solid #FF8C42;"
        "  background: rgba(255,255,255,0.15);"
        "}"
    );
    connect(m_passwordInput, &QLineEdit::returnPressed, this, [this]() {
        emit loginRequested(m_passwordInput->text());
    });
    layout->addWidget(m_passwordInput);

    // Login button
    m_loginButton = new QPushButton("Login", this);
    m_loginButton->setFixedHeight(40);
    m_loginButton->setCursor(Qt::PointingHandCursor);
    m_loginButton->setStyleSheet(
        "QPushButton {"
        "  background: #FF8C42;"
        "  border: none;"
        "  border-radius: 20px;"
        "  color: white;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "  background: #FF9A5C;"
        "}"
        "QPushButton:pressed {"
        "  background: #E07A38;"
        "}"
    );
    connect(m_loginButton, &QPushButton::clicked, this, [this]() {
        emit loginRequested(m_passwordInput->text());
    });
    layout->addWidget(m_loginButton);

    // Error label
    m_errorLabel = new QLabel(this);
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setStyleSheet(
        "QLabel { color: #FF5F57; font-size: 12px; }"
    );
    m_errorLabel->hide();
    layout->addWidget(m_errorLabel);

    // Shake animation for password error
    m_shakeAnim = new QPropertyAnimation(m_passwordInput, "pos", this);
    m_shakeAnim->setDuration(300);
    m_shakeAnim->setEasingCurve(QEasingCurve::InOutSine);
}

QString LoginForm::password() const
{
    return m_passwordInput->text();
}

void LoginForm::clear()
{
    m_passwordInput->clear();
    m_errorLabel->hide();
}

void LoginForm::showError(const QString &message)
{
    m_errorLabel->setText(message);
    m_errorLabel->show();
    m_passwordInput->clear();
    shakeAnimation();
}

void LoginForm::setFocusOnPassword()
{
    m_passwordInput->setFocus();
}

void LoginForm::paintEvent(QPaintEvent *)
{
    // Transparent — painting is handled by GreeterWindow
}

void LoginForm::shakeAnimation()
{
    QPoint startPos = m_passwordInput->pos();
    m_shakeAnim->setKeyValueAt(0.0, startPos);
    m_shakeAnim->setKeyValueAt(0.1, startPos + QPoint(-8, 0));
    m_shakeAnim->setKeyValueAt(0.3, startPos + QPoint(8, 0));
    m_shakeAnim->setKeyValueAt(0.5, startPos + QPoint(-6, 0));
    m_shakeAnim->setKeyValueAt(0.7, startPos + QPoint(6, 0));
    m_shakeAnim->setKeyValueAt(0.9, startPos + QPoint(-2, 0));
    m_shakeAnim->setKeyValueAt(1.0, startPos);
    m_shakeAnim->start();
}

} // namespace OrangixDM
