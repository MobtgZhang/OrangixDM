#ifndef ORANGIXDM_USERCARD_H
#define ORANGIXDM_USERCARD_H

#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include <QPropertyAnimation>

namespace OrangixDM {

class UserCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal cardOpacity READ cardOpacity WRITE setCardOpacity)

public:
    explicit UserCard(QWidget *parent = nullptr);

    void setUserName(const QString &name);
    void setAvatar(const QPixmap &avatar);
    void setSelected(bool selected);

    qreal cardOpacity() const { return m_cardOpacity; }
    void setCardOpacity(qreal opacity);

signals:
    void clicked();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QString m_userName;
    QPixmap m_avatar;
    bool m_selected = false;
    bool m_hovered = false;
    qreal m_cardOpacity = 1.0;

    static constexpr int AvatarSize = 96;
};

} // namespace OrangixDM

#endif // ORANGIXDM_USERCARD_H
