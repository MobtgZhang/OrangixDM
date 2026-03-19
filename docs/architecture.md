# Orangix Display Manager (OrangixDM) - 架构设计文档

## 1. 项目概述

OrangixDM 是 Orangix 桌面环境的登录管理器（Display Manager），替代 LightDM / SDDM，
提供统一的 Citrus Design 登录体验。

## 2. 核心功能

### 认证
- PAM（Pluggable Authentication Modules）集成
- 用户名/密码认证
- 自动登录支持
- 多用户切换

### 会话管理
- 枚举可用会话（Wayland / X11）
- 启动选定的桌面会话
- 会话关闭后返回登录界面

### 显示后端
- Wayland（首选，使用 QtWayland）
- X11（回退方案）
- 多显示器支持

## 3. 模块架构

```
OrangixDM/
├── src/
│   ├── greeter/          # 登录界面 UI
│   │   ├── GreeterWindow.h/cpp
│   │   ├── UserCard.h/cpp
│   │   └── LoginForm.h/cpp
│   ├── session/          # 会话管理
│   │   ├── SessionManager.h/cpp
│   │   └── SessionModel.h/cpp
│   ├── auth/             # PAM 认证
│   │   ├── PamAuthenticator.h/cpp
│   │   └── AuthContext.h/cpp
│   ├── backend/          # 显示后端
│   │   └── DisplayBackend.h/cpp
│   └── main.cpp
├── resources/
│   ├── icons/
│   └── themes/
└── docs/
```

## 4. UI 设计

### 登录界面布局
```
┌─────────────────────────────────────┐
│         (动态模糊背景)               │
│                                      │
│         ┌──────────────┐             │
│         │   用户头像     │             │
│         │   用户名       │             │
│         │  ┌──────────┐ │             │
│         │  │ 密码输入   │ │             │
│         │  └──────────┘ │             │
│         │  [登录按钮]    │             │
│         └──────────────┘             │
│                                      │
│  [电源] [会话选择]      [时间/日期]   │
└─────────────────────────────────────┘
```

### 视觉特效
- **背景**：壁纸 + Gaussian Blur（半径 40px）
- **用户卡片**：浮动玻璃卡片（Aero 风格毛玻璃）
- **输入框**：圆角 + 聚焦时发光边框（Orangix 橙色）
- **按钮**：半透明 + hover 发光效果

### 动画
| 动画 | 时长 | 效果 |
|------|------|------|
| 用户切换 | 300ms | 左右滑动 + 交叉淡入 |
| 登录成功 | 500ms | 渐隐 + 缩放放大 |
| 密码错误 | 300ms | 输入框左右抖动 |
| 初始加载 | 400ms | 从下方渐入 |

## 5. PAM 认证流程

```
用户输入 → GreeterWindow → PamAuthenticator → PAM 模块
                                    ↓
                              认证成功/失败
                                    ↓
                        SessionManager → 启动会话
```

## 6. 配置文件

位置：`/etc/orangix-dm/orangix-dm.conf`

```ini
[General]
DefaultSession=orangix-desktop.desktop
AutoLogin=false
AutoLoginUser=

[Theme]
Background=/usr/share/orangix-dm/backgrounds/default.jpg
BlurRadius=40
AccentColor=#FF8C42

[Display]
MinimumVT=7
```

## 7. 依赖

- Qt 6.x（Core, Gui, Widgets, DBus）
- PAM 开发库（libpam0g-dev）
- systemd（可选，用于 logind 集成）
