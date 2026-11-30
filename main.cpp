#include <QApplication>
#include <wiringPi.h>
#include <wiringPiI2C.h>

#include "mainwindow.h"
#include "controllogic.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // BCM GPIO Piny (OVEREN�)
    const int PIN_BURNER = 5;         // Rel� 1: Hor�k
    const int PIN_VALVE_OPEN = 6;     // Rel� 2: Ventil Otvori�
    const int PIN_VALVE_CLOSE = 13;   // Rel� 3: Ventil Zavrie�
    const int PIN_THERMOSTAT_IN = 23; // Vstup pre Termostat (TD)

    // --- Inicializ�cia GPIO ---
    if (wiringPiSetupGpio() == -1) {
        qCritical("Chyba: Nepodarilo sa inicializova� wiringPi!");
        return 1;
    }

    pinMode(PIN_BURNER, OUTPUT);
    pinMode(PIN_VALVE_OPEN, OUTPUT);
    pinMode(PIN_VALVE_CLOSE, OUTPUT);
    pinMode(PIN_THERMOSTAT_IN, INPUT);
    pullUpDnControl(PIN_THERMOSTAT_IN, PUD_UP);

    digitalWrite(PIN_BURNER, LOW);
    digitalWrite(PIN_VALVE_OPEN, LOW);
    digitalWrite(PIN_VALVE_CLOSE, LOW);

    // --- Inicializ�cia I2C (ADS1115?) ---
    const int I2C_ADDR = 0x48;
    int i2c_handle = wiringPiI2CSetup(I2C_ADDR);

    if (i2c_handle < 0) {
        qCritical("Chyba: Nepodarilo sa inicializova� I2C (ADS1115?). Skontrolujte zapojenie a povolenie I2C!");
    } else {
        qDebug() << "I2C Inicializovan� s handle:" << i2c_handle;
    }

    // Spustenie logiky a GUI
    ControlLogic logic(PIN_BURNER, PIN_VALVE_OPEN, PIN_VALVE_CLOSE, PIN_THERMOSTAT_IN, i2c_handle);
    MainWindow w(&logic);
    w.show();

    return a.exec();
}
