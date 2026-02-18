#include "DpiScaler.h"

#include <QtMath>

DpiScaler::DpiScaler(int baseWidth, int baseHeight)
    : m_baseWidth(baseWidth),
      m_baseHeight(baseHeight),
      m_scaleW(1.0),
      m_scaleH(1.0),
      m_scale(1.0) {}

void DpiScaler::updateForWindow(const QSize& currentWindow) {
    if (currentWindow.width() <= 0 || currentWindow.height() <= 0) {
        return;
    }

    m_scaleW = qreal(currentWindow.width()) / qreal(m_baseWidth);
    m_scaleH = qreal(currentWindow.height()) / qreal(m_baseHeight);
    m_scale = qMin(m_scaleW, m_scaleH);

    // Clamp to a practical range to keep UI usable on extreme aspect ratios.
    m_scale = qBound(0.65, m_scale, 1.8);
}

int DpiScaler::scaleW(int px) const {
    return qMax(1, qRound(px * m_scaleW));
}

int DpiScaler::scaleH(int px) const {
    return qMax(1, qRound(px * m_scaleH));
}

int DpiScaler::scale(int px) const {
    return qMax(1, qRound(px * m_scale));
}

QFont DpiScaler::scaledFont(int pointSize, QFont::Weight weight) const {
    QFont font;
    font.setPointSize(qMax(7, qRound(pointSize * m_scale)));
    font.setWeight(weight);
    return font;
}
