cmake_minimum_required(VERSION 3.16)
project(OrangixDM VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets DBus)

set(SOURCES
    src/main.cpp
    src/greeter/GreeterWindow.cpp
    src/greeter/UserCard.cpp
    src/greeter/LoginForm.cpp
    src/session/SessionManager.cpp
    src/session/SessionModel.cpp
    src/auth/AuthContext.cpp
    src/backend/DisplayBackend.cpp
)

set(HEADERS
    src/greeter/GreeterWindow.h
    src/greeter/UserCard.h
    src/greeter/LoginForm.h
    src/session/SessionManager.h
    src/session/SessionModel.h
    src/auth/AuthContext.h
    src/backend/DisplayBackend.h
)

set(RESOURCES
    resources/icons.qrc
)

add_executable(orangix-dm ${SOURCES} ${HEADERS} ${RESOURCES})

target_include_directories(orangix-dm PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(orangix-dm PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::DBus
)

# Optional PAM support
find_library(PAM_LIBRARY pam)
if(PAM_LIBRARY)
    target_link_libraries(orangix-dm PRIVATE ${PAM_LIBRARY})
    target_compile_definitions(orangix-dm PRIVATE HAVE_PAM=1)
endif()

install(TARGETS orangix-dm DESTINATION bin)
install(FILES resources/orangix-dm.conf DESTINATION /etc/orangix-dm/ OPTIONAL)
