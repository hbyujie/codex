#include "MainWindow.h"

#include <QBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      m_scaler(1920, 1080),
      m_centralWidget(nullptr),
      m_rootLayout(nullptr),
      m_title(nullptr),
      m_description(nullptr),
      m_primaryBtn(nullptr),
      m_secondaryBtn(nullptr) {
    resize(1200, 760);
    setupUi();
    m_scaler.updateForWindow(size());
    applyAdaptiveLayout();
    applyAdaptiveStyle();
}

void MainWindow::setupUi() {
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    m_rootLayout = new QBoxLayout(QBoxLayout::LeftToRight, m_centralWidget);

    auto* leftPanel = new QVBoxLayout();
    auto* rightPanel = new QVBoxLayout();

    m_title = new QLabel(tr("Qt5 Resolution-Adaptive UI"), this);
    m_description = new QLabel(
        tr("This template demonstrates a practical pattern for scaling spacing,"
           " font sizes, and layout based on window resolution."),
        this);
    m_description->setWordWrap(true);

    m_primaryBtn = new QPushButton(tr("Primary Action"), this);
    m_secondaryBtn = new QPushButton(tr("Secondary Action"), this);

    leftPanel->addWidget(m_title);
    leftPanel->addWidget(m_description);
    leftPanel->addStretch();

    rightPanel->addWidget(m_primaryBtn);
    rightPanel->addWidget(m_secondaryBtn);
    rightPanel->addStretch();

    m_rootLayout->addLayout(leftPanel, 3);
    m_rootLayout->addLayout(rightPanel, 2);
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    m_scaler.updateForWindow(event->size());
    applyAdaptiveLayout();
    applyAdaptiveStyle();
}

void MainWindow::applyAdaptiveLayout() {
    const QSize s = size();
    const bool compactMode = s.width() < 900 || s.width() < s.height();

    m_rootLayout->setDirection(compactMode ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);

    const int margin = m_scaler.scale(24);
    const int spacing = m_scaler.scale(18);

    m_rootLayout->setContentsMargins(margin, margin, margin, margin);
    m_rootLayout->setSpacing(spacing);
}

void MainWindow::applyAdaptiveStyle() {
    m_title->setFont(m_scaler.scaledFont(24, QFont::Bold));
    m_description->setFont(m_scaler.scaledFont(12));

    m_primaryBtn->setFont(m_scaler.scaledFont(11, QFont::DemiBold));
    m_secondaryBtn->setFont(m_scaler.scaledFont(11));

    const int btnHeight = m_scaler.scale(46);
    m_primaryBtn->setMinimumHeight(btnHeight);
    m_secondaryBtn->setMinimumHeight(btnHeight);

    m_primaryBtn->setStyleSheet(QStringLiteral(
        "QPushButton {"
        " border: none;"
        " border-radius: 8px;"
        " background: #2F7AF8;"
        " color: white;"
        " padding: 8px 14px;"
        "}"
        "QPushButton:hover { background: #2568d5; }"));

    m_secondaryBtn->setStyleSheet(QStringLiteral(
        "QPushButton {"
        " border: 1px solid #aab3c5;"
        " border-radius: 8px;"
        " background: white;"
        " color: #1f2d3d;"
        " padding: 8px 14px;"
        "}"
        "QPushButton:hover { background: #f3f6fb; }"));
}
