#include "UserCard.h"

#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QFont>

namespace OrangixDM {

UserCard::UserCard(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(120, 140);
    setCursor(Qt::PointingHandCursor);
}

void UserCard::setUserName(const QString &name)
{
    m_userName = name;
    update();
}

void UserCard::setAvatar(const QPixmap &avatar)
{
    m_avatar = avatar;
    update();
}

void UserCard::setSelected(bool selected)
{
    m_selected = selected;
    update();
}

void UserCard::setCardOpacity(qreal opacity)
{
    m_cardOpacity = opacity;
    update();
}

void UserCard::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.setOpacity(m_cardOpacity);

    // Avatar circle
    int avatarX = (width() - AvatarSize) / 2;
    int avatarY = 8;

    QPainterPath clipPath;
    clipPath.addEllipse(avatarX, avatarY, AvatarSize, AvatarSize);

    if (!m_avatar.isNull()) {
        painter.save();
        painter.setClipPath(clipPath);
        painter.drawPixmap(avatarX, avatarY, AvatarSize, AvatarSize, m_avatar);
        painter.restore();
    } else {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(80, 80, 90));
        painter.drawEllipse(avatarX, avatarY, AvatarSize, AvatarSize);

        // Default user icon
        painter.setPen(QColor(200, 200, 200));
        QFont iconFont("Sans", 32);
        painter.setFont(iconFont);
        painter.drawText(QRect(avatarX, avatarY, AvatarSize, AvatarSize),
                         Qt::AlignCenter, "👤");
    }

    // Avatar border
    QPen borderPen(m_selected ? QColor(0xFF, 0x8C, 0x42) : QColor(255, 255, 255, 150),
                   m_selected ? 3 : 2);
    painter.setPen(borderPen);
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(avatarX, avatarY, AvatarSize, AvatarSize);

    // Hover glow
    if (m_hovered && !m_selected) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0xFF, 0x8C, 0x42, 30));
        painter.drawEllipse(avatarX - 4, avatarY - 4, AvatarSize + 8, AvatarSize + 8);
    }

    // Username
    painter.setPen(QColor(255, 255, 255, m_selected ? 255 : 180));
    QFont nameFont("Sans", 11, m_selected ? QFont::Bold : QFont::Normal);
    painter.setFont(nameFont);
    painter.drawText(QRect(0, AvatarSize + 16, width(), 24),
                     Qt::AlignHCenter, m_userName);
}

void UserCard::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        emit clicked();
}

void UserCard::enterEvent(QEnterEvent *)
{
    m_hovered = true;
    update();
}

void UserCard::leaveEvent(QEvent *)
{
    m_hovered = false;
    update();
}

} // namespace OrangixDM
