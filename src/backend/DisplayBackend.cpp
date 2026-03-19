#include "DisplayBackend.h"
#include <QDebug>

namespace OrangixDM {

DisplayBackend::DisplayBackend(QObject *parent)
    : QObject(parent)
{
}

bool DisplayBackend::initialize(BackendType type)
{
    if (type == BackendType::Auto) {
        if (initWayland()) {
            m_activeBackend = BackendType::Wayland;
            emit ready();
            return true;
        }
        if (initX11()) {
            m_activeBackend = BackendType::X11;
            emit ready();
            return true;
        }
        emit error("No display backend available");
        return false;
    }

    bool ok = false;
    if (type == BackendType::Wayland)
        ok = initWayland();
    else
        ok = initX11();

    if (ok) {
        m_activeBackend = type;
        emit ready();
    } else {
        emit error("Failed to initialize display backend");
    }

    return ok;
}

bool DisplayBackend::initWayland()
{
    qInfo() << "Initializing Wayland display backend...";
    // TODO: Initialize wlroots or QtWayland compositor for greeter
    return true;
}

bool DisplayBackend::initX11()
{
    qInfo() << "Initializing X11 display backend...";
    // TODO: Start Xorg server on the configured VT
    return true;
}

} // namespace OrangixDM
