#include <QApplication>
#include <QDebug>

#include "greeter/GreeterWindow.h"
#include "session/SessionManager.h"
#include "auth/AuthContext.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("OrangixDM");
    app.setApplicationVersion("0.1.0");
    app.setOrganizationName("Orangix");

    qInfo() << "Starting Orangix Display Manager v" << app.applicationVersion();

    OrangixDM::AuthContext authContext;
    OrangixDM::SessionManager sessionManager;

    OrangixDM::GreeterWindow greeter(&authContext, &sessionManager);
    greeter.showFullScreen();

    return app.exec();
}
