# Qt 自适应界面框架示例

这是一个基于 **Qt Widgets + CMake** 的界面框架模板，用于在不同分辨率显示器下自动适配 UI。

## 核心能力

- 以 `1920x1080` 作为基准分辨率，自动计算缩放系数。
- 根据可用屏幕尺寸动态缩放字体，并设置窗口最小尺寸。
- 使用布局比例（侧边栏 : 内容区 = `1 : 3`）保持结构稳定。
- 在窗口 resize / 首次 show / 显示器切换后自动重新计算。

## 目录结构

- `include/AdaptiveScaleManager.h`: 自适配缩放管理器。
- `include/MainWindow.h`: 主窗口声明。
- `src/AdaptiveScaleManager.cpp`: 缩放计算与递归应用。
- `src/MainWindow.cpp`: 响应式布局与交互逻辑。
- `src/main.cpp`: 程序入口。

## 构建方式

```bash
cmake -S . -B build
cmake --build build
./build/QtAdaptiveFramework
```

> 依赖：Qt6 Widgets（确保 `find_package(Qt6 COMPONENTS Widgets REQUIRED)` 可找到本地 Qt 安装）。
