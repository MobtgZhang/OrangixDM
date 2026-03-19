# Orangix Display Manager (OrangixDM)

Orangix 自研登录管理器，替代 LightDM / SDDM。

## 功能

- Aero 风格毛玻璃登录界面
- PAM 认证集成
- 多用户选择（头像 + 动画切换）
- Wayland / X11 会话选择
- 自动登录支持

## 构建

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt6
make -j$(nproc)
```

## 依赖

- Qt 6.x (Core, Gui, Widgets, DBus)
- PAM 开发库 (libpam0g-dev)
- CMake 3.16+
- C++17 编译器
