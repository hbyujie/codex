#include "AdaptiveScaleManager.h"

#include <QApplication>

#include <algorithm>
#include <QFont>
#include <QScreen>
#include <QWidget>

AdaptiveScaleManager::AdaptiveScaleManager(QWidget* rootWidget, QSize baseline)
    : QObject(rootWidget), m_rootWidget(rootWidget), m_baseline(baseline) {
    if (auto* app = qApp) {
        connect(app, &QGuiApplication::screenAdded, this, &AdaptiveScaleManager::applyScale);
        connect(app, &QGuiApplication::primaryScreenChanged, this, &AdaptiveScaleManager::applyScale);
    }

}

double AdaptiveScaleManager::scaleFactor() const {
    return m_scaleFactor;
}

void AdaptiveScaleManager::applyScale() {
    if (!m_rootWidget) {
        return;
    }

    QScreen* screen = m_rootWidget->screen();
    if (!screen && qApp) {
        screen = qApp->primaryScreen();
    }
    if (!screen) {
        return;
    }

    const QSize current = screen->availableGeometry().size();
    const double widthRatio = static_cast<double>(current.width()) / m_baseline.width();
    const double heightRatio = static_cast<double>(current.height()) / m_baseline.height();

    m_scaleFactor = std::clamp(std::min(widthRatio, heightRatio), 0.75, 1.8);

    applyWidgetStyleRecursively(m_rootWidget, m_scaleFactor);

    const int scaledMinWidth = static_cast<int>(900 * m_scaleFactor);
    const int scaledMinHeight = static_cast<int>(540 * m_scaleFactor);
    m_rootWidget->setMinimumSize(scaledMinWidth, scaledMinHeight);
}

void AdaptiveScaleManager::applyWidgetStyleRecursively(QWidget* widget, double factor) {
    if (!widget) {
        return;
    }

    QFont font = widget->font();
    const qreal baseSize = font.pointSizeF() > 0 ? font.pointSizeF() : 10.0;
    font.setPointSizeF(baseSize * factor);
    widget->setFont(font);

    const auto children = widget->findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly);
    for (QWidget* child : children) {
        applyWidgetStyleRecursively(child, factor);
    }
}
