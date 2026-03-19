#include "GreeterWindow.h"

#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QDateTime>
#include <QTimer>
#include <QScreen>
#include <QApplication>
#include <QDebug>
#include <QProcess>

namespace OrangixDM {

GreeterWindow::GreeterWindow(AuthContext *auth, SessionManager *sessions, QWidget *parent)
    : QWidget(parent, Qt::FramelessWindowHint)
    , m_auth(auth)
    , m_sessions(sessions)
{
    setAttribute(Qt::WA_TranslucentBackground, false);
    setMinimumSize(800, 600);

    connect(m_auth, &AuthContext::authenticationFinished,
            this, &GreeterWindow::onAuthResult);

    loadBackground();
    setupUI();
    loadUsers();
}

void GreeterWindow::setupUI()
{
    // Clock (top-right)
    m_clockLabel = new QLabel(this);
    m_clockLabel->setStyleSheet(
        "QLabel { color: rgba(255,255,255,0.85); font-size: 14px; }"
    );
    auto *clockTimer = new QTimer(this);
    connect(clockTimer, &QTimer::timeout, this, [this]() {
        m_clockLabel->setText(QDateTime::currentDateTime().toString("HH:mm  ddd MMM d"));
    });
    clockTimer->start(1000);
    m_clockLabel->setText(QDateTime::currentDateTime().toString("HH:mm  ddd MMM d"));

    // Login form
    m_loginForm = new LoginForm(this);
    connect(m_loginForm, &LoginForm::loginRequested,
            this, &GreeterWindow::onLoginRequested);

    // Session selector
    m_sessionCombo = new QComboBox(this);
    m_sessionCombo->setStyleSheet(
        "QComboBox {"
        "  background: rgba(255,255,255,0.1);"
        "  border: 1px solid rgba(255,255,255,0.2);"
        "  border-radius: 12px;"
        "  color: rgba(255,255,255,0.7);"
        "  padding: 4px 12px;"
        "  min-width: 140px;"
        "}"
        "QComboBox::drop-down { border: none; }"
        "QComboBox QAbstractItemView {"
        "  background: rgba(30,30,30,0.95);"
        "  border: 1px solid rgba(255,255,255,0.1);"
        "  color: white;"
        "  selection-background-color: rgba(255,140,66,0.4);"
        "}"
    );

    for (const auto &session : m_sessions->availableSessions()) {
        QString label = session.name + " (" + session.type + ")";
        m_sessionCombo->addItem(label, session.id);
    }
    connect(m_sessionCombo, &QComboBox::currentIndexChanged, this, [this](int idx) {
        QString sessionId = m_sessionCombo->itemData(idx).toString();
        m_sessions->setCurrentSession(sessionId);
    });

    // Power button
    m_powerBtn = new QPushButton("⏻", this);
    m_powerBtn->setFixedSize(32, 32);
    m_powerBtn->setCursor(Qt::PointingHandCursor);
    m_powerBtn->setStyleSheet(
        "QPushButton {"
        "  background: rgba(255,255,255,0.1);"
        "  border: 1px solid rgba(255,255,255,0.15);"
        "  border-radius: 16px;"
        "  color: rgba(255,255,255,0.7);"
        "  font-size: 16px;"
        "}"
        "QPushButton:hover { background: rgba(255,80,80,0.3); color: white; }"
    );
}

void GreeterWindow::loadUsers()
{
    // Read system users (for now, use current user as placeholder)
    QProcess proc;
    proc.start("sh", QStringList() << "-c"
               << "getent passwd | awk -F: '$3 >= 1000 && $3 < 65534 {print $1}'");
    proc.waitForFinished(2000);

    QStringList users;
    if (proc.exitCode() == 0) {
        users = QString(proc.readAllStandardOutput()).trimmed().split('\n');
    }

    if (users.isEmpty())
        users << "user";

    for (const QString &user : users) {
        auto *card = new UserCard(this);
        card->setUserName(user);
        connect(card, &UserCard::clicked, this, &GreeterWindow::onUserSelected);
        m_userCards.append(card);
    }

    if (!m_userCards.isEmpty()) {
        m_userCards.first()->setSelected(true);
        m_selectedUser = users.first();
    }

    positionElements();
}

void GreeterWindow::loadBackground()
{
    // Try to load configured background
    QString bgPath = "/usr/share/orangix-dm/backgrounds/default.jpg";
    m_background = QPixmap(bgPath);

    // Blurred version will be generated in paintEvent if needed
}

void GreeterWindow::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Background
    if (!m_background.isNull()) {
        painter.drawPixmap(rect(), m_background);
        // Darken overlay
        painter.fillRect(rect(), QColor(0, 0, 0, 100));
    } else {
        // Default gradient
        QLinearGradient gradient(0, 0, width(), height());
        gradient.setColorAt(0.0, QColor(25, 25, 45));
        gradient.setColorAt(0.3, QColor(35, 30, 55));
        gradient.setColorAt(0.7, QColor(30, 25, 50));
        gradient.setColorAt(1.0, QColor(20, 20, 40));
        painter.fillRect(rect(), gradient);

        // Subtle Orangix accent glow
        QRadialGradient glow(width() * 0.5, height() * 0.4, width() * 0.4);
        glow.setColorAt(0.0, QColor(0xFF, 0x8C, 0x42, 15));
        glow.setColorAt(1.0, Qt::transparent);
        painter.fillRect(rect(), glow);
    }

    // Glass login card
    int cardHeight = 320;
    QRect cardRect(
        (width() - CardWidth) / 2,
        (height() - cardHeight) / 2 - 20,
        CardWidth,
        cardHeight
    );
    drawGlassCard(painter, cardRect);
}

void GreeterWindow::drawGlassCard(QPainter &painter, const QRect &rect)
{
    QPainterPath path;
    path.addRoundedRect(QRectF(rect), CardRadius, CardRadius);

    // Shadow
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 60));
    painter.drawPath(path.translated(0, 8));

    // Glass fill
    QLinearGradient gradient(rect.topLeft(), rect.bottomLeft());
    gradient.setColorAt(0.0, QColor(255, 255, 255, 25));
    gradient.setColorAt(0.5, QColor(255, 255, 255, 15));
    gradient.setColorAt(1.0, QColor(255, 255, 255, 8));

    painter.setBrush(gradient);
    painter.drawPath(path);

    // Border
    painter.setPen(QPen(QColor(255, 255, 255, 50), 1));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
}

void GreeterWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    positionElements();
}

void GreeterWindow::positionElements()
{
    int centerX = width() / 2;
    int centerY = height() / 2;

    // Position user cards (centered horizontally)
    int totalCardsWidth = m_userCards.size() * 120 + (m_userCards.size() - 1) * 8;
    int cardsStartX = centerX - totalCardsWidth / 2;
    int cardsY = centerY - 160;

    for (int i = 0; i < m_userCards.size(); ++i) {
        m_userCards[i]->move(cardsStartX + i * 128, cardsY);
    }

    // Position login form below user cards
    if (m_loginForm) {
        m_loginForm->move(centerX - m_loginForm->width() / 2, centerY + 20);
    }

    // Clock top-right
    if (m_clockLabel) {
        m_clockLabel->adjustSize();
        m_clockLabel->move(width() - m_clockLabel->width() - 24, height() - 40);
    }

    // Session combo bottom-center
    if (m_sessionCombo) {
        m_sessionCombo->move(centerX - m_sessionCombo->width() / 2, height() - 48);
    }

    // Power button bottom-left
    if (m_powerBtn) {
        m_powerBtn->move(24, height() - 48);
    }
}

void GreeterWindow::onLoginRequested(const QString &password)
{
    if (m_selectedUser.isEmpty())
        return;
    m_auth->authenticate(m_selectedUser, password);
}

void GreeterWindow::onAuthResult(AuthResult result)
{
    if (result == AuthResult::Success) {
        qInfo() << "Authentication successful for:" << m_selectedUser;
        m_sessions->startSession(m_selectedUser);
    } else {
        m_loginForm->showError("Incorrect password. Please try again.");
    }
}

void GreeterWindow::onUserSelected()
{
    auto *card = qobject_cast<UserCard *>(sender());
    if (!card)
        return;

    for (auto *c : m_userCards)
        c->setSelected(false);

    card->setSelected(true);
    m_selectedUser = card->property("userName").toString();

    // Fallback: find username from card list
    int idx = m_userCards.indexOf(card);
    if (idx >= 0) {
        QProcess proc;
        proc.start("sh", QStringList() << "-c"
                   << "getent passwd | awk -F: '$3 >= 1000 && $3 < 65534 {print $1}'");
        proc.waitForFinished(1000);
        QStringList users = QString(proc.readAllStandardOutput()).trimmed().split('\n');
        if (idx < users.size())
            m_selectedUser = users.at(idx);
    }

    m_loginForm->clear();
    m_loginForm->setFocusOnPassword();
}

} // namespace OrangixDM
