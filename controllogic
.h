#ifndef CONTROLLOGIC_H
#define CONTROLLOGIC_H

#include <QObject>
#include <QTimer>

class ControlLogic : public QObject
{
    Q_OBJECT
public:
    explicit ControlLogic(int burnerPin, int openPin, int closePin, int thermostatInPin, int i2cHandle, QObject *parent = nullptr);

    // Teplotn� premenn� (Aktu�lne stavy)
    double accuTemp1_T1 = 0.0;
    double accuTemp2_T2 = 0.0;
    double boilerTemp_T3 = 0.0;
    double circuitOutputTemp = 0.0;
    bool thermostatIsActive = false;

    // Konfigura�n� premenn� (Nastavite�n� cez GUI)
    double TARGET_BOILER_TEMP = 80.0;
    double MIN_ACCU_START = 50.0;
    double MAX_ACCU_STOP = 70.0;
    double TARGET_OUTPUT_TEMP = 60.0;

private:
    QTimer *timer;
    int m_burnerPin;
    int m_valveOpenPin;
    int m_valveClosePin;
    int m_thermostatInPin;

    int i2c_handle;

    enum AdcChannel {
        CHANNEL_T1 = 0,
        CHANNEL_T2 = 1,
        CHANNEL_T3 = 2,
        CHANNEL_TOUT = 3
    };

    // I/O a Logika
    double readTemperature(AdcChannel channel);
    int readAdcRaw(AdcChannel channel);
    bool readThermostatState();
    void setBurner(bool on);
    void controlValve();

private slots:
    void controlLoop(); // Hlavn� slu�ka riadenia

signals:
    // Sign�l pre aktualiz�ciu GUI
    void statusUpdated(double t1, double t2, double t3, double tout, bool burnerOn, bool thermostatActive, const QString& valveState);

public slots:
    // Slot pre prij�manie nov�ch nastaven� z GUI
    void updateSetpoints(double maxBoiler, double maxAccu, double minAccu, double targetOut);
};

#endif // CONTROLLOGIC_H
