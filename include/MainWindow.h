#pragma once

#include "AdaptiveScaleManager.h"

#include <QMainWindow>
#include <memory>

class QLabel;
class QPushButton;
class QResizeEvent;

class MainWindow final : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();

protected:
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

private slots:
    void onToggleSidebar();

private:
    QWidget* createCenterPanel();
    QWidget* createSidebar();

    std::unique_ptr<AdaptiveScaleManager> m_scaleManager;
    QLabel* m_statusLabel{nullptr};
    QWidget* m_sidebar{nullptr};
    bool m_sidebarVisible{true};
};
