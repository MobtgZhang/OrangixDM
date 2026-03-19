#ifndef ORANGIXDM_DISPLAYBACKEND_H
#define ORANGIXDM_DISPLAYBACKEND_H

#include <QObject>
#include <QString>

namespace OrangixDM {

class DisplayBackend : public QObject
{
    Q_OBJECT

public:
    enum class BackendType {
        Wayland,
        X11,
        Auto
    };

    explicit DisplayBackend(QObject *parent = nullptr);

    bool initialize(BackendType type = BackendType::Auto);
    BackendType activeBackend() const { return m_activeBackend; }
    int virtualTerminal() const { return m_vt; }

signals:
    void ready();
    void error(const QString &message);

private:
    bool initWayland();
    bool initX11();

    BackendType m_activeBackend = BackendType::Auto;
    int m_vt = 7;
};

} // namespace OrangixDM

#endif // ORANGIXDM_DISPLAYBACKEND_H
