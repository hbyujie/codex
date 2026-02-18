# Qt5 Resolution-Adaptive UI Framework Template

This repository provides a **Qt5-based, resolution-adaptive UI template** that can be used as a project starter.

## What is included

- High-DPI setup for Qt5 (`AA_EnableHighDpiScaling`, `AA_UseHighDpiPixmaps`)
- A reusable `DpiScaler` utility for:
  - proportional size scaling
  - adaptive spacing/margins
  - adaptive font sizing
- A sample `MainWindow` that demonstrates:
  - breakpoint-based layout switching (vertical / horizontal)
  - adaptive widget sizes and styles
  - resize-driven reflow behavior

## Quick start

```bash
cd qt5-resolution-adaptive-template
qmake AdaptiveUi.pro
make
./AdaptiveUi
```

## Target

- Qt 5.12+ (works with Qt Widgets)
