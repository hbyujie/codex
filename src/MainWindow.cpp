#include "MainWindow.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>
#include <QShowEvent>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow() {
    setWindowTitle(QStringLiteral("Qt 自适应界面框架"));

    auto* root = new QWidget(this);
    auto* rootLayout = new QHBoxLayout(root);
    rootLayout->setContentsMargins(16, 16, 16, 16);
    rootLayout->setSpacing(12);

    m_sidebar = createSidebar();
    rootLayout->addWidget(m_sidebar, 1);
    rootLayout->addWidget(createCenterPanel(), 3);

    setCentralWidget(root);

    m_scaleManager = std::make_unique<AdaptiveScaleManager>(this);
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    if (m_scaleManager) {
        m_scaleManager->applyScale();
    }
}

void MainWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    if (m_scaleManager) {
        m_scaleManager->applyScale();
    }
}

void MainWindow::onToggleSidebar() {
    m_sidebarVisible = !m_sidebarVisible;
    if (m_sidebar) {
        m_sidebar->setVisible(m_sidebarVisible);
    }

    if (m_statusLabel && m_scaleManager) {
        m_statusLabel->setText(
            QStringLiteral("侧边栏: %1 | 缩放系数: %2")
                .arg(m_sidebarVisible ? QStringLiteral("显示") : QStringLiteral("隐藏"))
                .arg(QString::number(m_scaleManager->scaleFactor(), 'f', 2)));
    }
}

QWidget* MainWindow::createSidebar() {
    auto* sidebar = new QWidget(this);
    sidebar->setObjectName(QStringLiteral("sidebar"));

    auto* layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(8);

    for (int i = 1; i <= 6; ++i) {
        auto* button = new QPushButton(QStringLiteral("菜单项 %1").arg(i), sidebar);
        button->setMinimumHeight(36);
        layout->addWidget(button);
    }

    layout->addStretch();
    return sidebar;
}

QWidget* MainWindow::createCenterPanel() {
    auto* panel = new QWidget(this);
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(14);

    auto* title = new QLabel(QStringLiteral("分辨率自适配主内容区"), panel);
    title->setStyleSheet(QStringLiteral("font-weight: 600;"));

    auto* description = new QLabel(
        QStringLiteral("该框架基于布局权重 + 字体缩放策略，自动适配高分屏与低分辨率场景。\n"
                       "拖动窗口或切换显示器后会重新计算缩放系数。"),
        panel);
    description->setWordWrap(true);

    auto* toggleButton = new QPushButton(QStringLiteral("显示/隐藏侧边栏"), panel);
    connect(toggleButton, &QPushButton::clicked, this, &MainWindow::onToggleSidebar);

    m_statusLabel = new QLabel(QStringLiteral("侧边栏: 显示 | 缩放系数: 1.00"), panel);

    layout->addWidget(title);
    layout->addWidget(description);
    layout->addWidget(toggleButton);
    layout->addWidget(m_statusLabel);
    layout->addStretch();

    return panel;
}
