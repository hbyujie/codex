#ifndef DPISCALER_H
#define DPISCALER_H

#include <QFont>
#include <QSize>

class DpiScaler {
public:
    DpiScaler(int baseWidth = 1920, int baseHeight = 1080);

    void updateForWindow(const QSize& currentWindow);

    int scaleW(int px) const;
    int scaleH(int px) const;
    int scale(int px) const;

    QFont scaledFont(int pointSize, QFont::Weight weight = QFont::Normal) const;

private:
    int m_baseWidth;
    int m_baseHeight;
    qreal m_scaleW;
    qreal m_scaleH;
    qreal m_scale;
};

#endif // DPISCALER_H
