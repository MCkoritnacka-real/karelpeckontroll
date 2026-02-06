#include "mainwindow.h"
#include "ui_mainwindow.h" // Vygenerovaný súbor z Qt Designer
#include <QDebug>

MainWindow::MainWindow(ControlLogic *logic, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), m_logic(logic)
{
    ui->setupUi(this); 
    this->setWindowTitle("Horská Atack - Riadiaci systém");

    // 1. Prepojenie: LOGIKA -> GUI (Aktuálny stav)
    connect(m_logic, &ControlLogic::statusUpdated, this, &MainWindow::handleStatusUpdate);

    // 2. Prepojenie: GUI -> LOGIKA (Nastavenia)
    
    // Tieto signály sa spustia vždy, keď používateľ zmení hodnotu v SpinBoxe
    connect(ui->spinBox_MaxBoiler, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::sendSetpointsToLogic);
    connect(ui->spinBox_MaxAccu, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::sendSetpointsToLogic);
    connect(ui->spinBox_MinAccu, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::sendSetpointsToLogic);
    connect(ui->spinBox_TargetOut, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::sendSetpointsToLogic);

    // Počiatočné hodnoty
    ui->spinBox_MaxBoiler->setValue(m_logic->TARGET_BOILER_TEMP);
    ui->spinBox_MaxAccu->setValue(m_logic->MAX_ACCU_STOP);
    ui->spinBox_MinAccu->setValue(m_logic->MIN_ACCU_START);
    ui->spinBox_TargetOut->setValue(m_logic->TARGET_OUTPUT_TEMP);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Slot pre príjem a zobrazenie aktuálnych dát
void MainWindow::handleStatusUpdate(double t1, double t2, double t3, double tout, bool burnerOn, bool thermostatActive, const QString& valveState)
{
    // Aktualizácia teplôt
    ui->label_T3_Kotol->setText(QString::number(t3, 'f', 1) + " °C");
    ui->label_T1_Accu1->setText(QString::number(t1, 'f', 1) + " °C");
    ui->label_T2_Accu2->setText(QString::number(t2, 'f', 1) + " °C");
    ui->label_T_Out->setText(QString::number(tout, 'f', 1) + " °C");

    // Aktualizácia stavov
    ui->label_BurnerStatus->setText(burnerOn ? "ZAPNUTÝ" : "VYPNUTÝ");
    ui->label_BurnerStatus->setStyleSheet(QString("background-color: %1").arg(burnerOn ? "#D4EDDA" : "#F8D7DA")); 
    
    ui->label_TermostatStatus->setText(thermostatActive ? "ŽIADA TEPLO" : "VYPNUTÝ");
    ui->label_ValveStatus->setText(valveState);
}

// Slot pre odoslanie nových nastavení do ControlLogic
void MainWindow::sendSetpointsToLogic()
{
    double maxBoiler = ui->spinBox_MaxBoiler->value();
    double maxAccu = ui->spinBox_MaxAccu->value();
    double minAccu = ui->spinBox_MinAccu->value();
    double targetOut = ui->spinBox_TargetOut->value();
    
    m_logic->updateSetpoints(maxBoiler, maxAccu, minAccu, targetOut);
}