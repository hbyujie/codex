#pragma once

#include <QObject>
#include <QPointer>
#include <QSize>

class QWidget;

class AdaptiveScaleManager final : public QObject {
    Q_OBJECT
public:
    explicit AdaptiveScaleManager(QWidget* rootWidget, QSize baseline = {1920, 1080});

    [[nodiscard]] double scaleFactor() const;

public slots:
    void applyScale();

private:
    void applyWidgetStyleRecursively(QWidget* widget, double factor);

    QPointer<QWidget> m_rootWidget;
    QSize m_baseline;
    double m_scaleFactor{1.0};
};
