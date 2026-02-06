#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "controllogic.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(ControlLogic *logic, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleStatusUpdate(double t1, double t2, double t3, double tout, bool burnerOn, bool thermostatActive, const QString& valveState);
    void sendSetpointsToLogic();

private:
    Ui::MainWindow *ui;
    ControlLogic *m_logic;
};

#endif // MAINWINDOW_H