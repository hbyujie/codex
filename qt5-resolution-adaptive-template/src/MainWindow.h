#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QPushButton;
class QBoxLayout;

#include "DpiScaler.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void setupUi();
    void applyAdaptiveStyle();
    void applyAdaptiveLayout();

    DpiScaler m_scaler;

    QWidget* m_centralWidget;
    QBoxLayout* m_rootLayout;

    QLabel* m_title;
    QLabel* m_description;
    QPushButton* m_primaryBtn;
    QPushButton* m_secondaryBtn;
};

#endif // MAINWINDOW_H
