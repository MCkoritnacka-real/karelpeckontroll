#ifndef CONTROLLOGIC_H
#define CONTROLLOGIC_H

#include <QObject>
#include <QTimer>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include "ads1115.h"

enum AdcChannel {
    CHANNEL_T1 = 1,
    CHANNEL_T2 = 0,
    CHANNEL_T3 = 3,
    CHANNEL_TOUT = 2
};

class ControlLogic : public QObject {
    Q_OBJECT
public:
    explicit ControlLogic(int burnerPin, int openPin, int closePin, int thermostatInPin,
                          QString i2cBus, int i2cAddr, QObject *parent = nullptr);

    double readTemperature(AdcChannel channel);

    // Premenné musia byť PUBLIC, aby ich videlo MainWindow
    double TARGET_BOILER_TEMP = 80.0;
    double MAX_ACCU_STOP = 60.0;
    double MIN_ACCU_START = 40.0;
    double TARGET_OUTPUT_TEMP = 30.0;

public slots:
    void updateSetpoints(double maxBoiler, double maxAccu, double minAccu, double targetOut);

signals:
    void statusUpdated(double t1, double t2, double t3, double tout,
                       bool burner, bool thermostat, QString status);

private slots:
    void controlLoop();
    void logLoop();

private:
    ADS1115 *adc;
    QTimer *timer;
    QTimer *dbTimer;
    QSqlDatabase db;

    int m_burnerPin, m_valveOpenPin, m_valveClosePin, m_thermostatInPin;
    double accuTemp1_T1, accuTemp2_T2, boilerTemp_T3, circuitOutputTemp;
    bool thermostatIsActive;

    bool initDatabase();
    void logDataToDatabase(double t1, double t2, double t3, double tout);
};

#endif
