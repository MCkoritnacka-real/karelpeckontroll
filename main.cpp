#include <QApplication>
#include <wiringPi.h>
#include <QDebug>
#include "mainwindow.h"
#include "controllogic.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Definícia GPIO pinov (BCM číslovanie)
    const int PIN_BURNER = 24;
    const int PIN_VALVE_OPEN = 25;
    const int PIN_VALVE_CLOSE = 8;
    const int PIN_THERMOSTAT_IN = 23;

    // Inicializácia wiringPi
    if (wiringPiSetupGpio() == -1) {
        qCritical("Chyba: Nepodarilo sa inicializovať wiringPi!");
        return 1;
    }

    // Parametre pre ADS1115
    QString i2cBus = "/dev/i2c-1";
    int i2cAddr = 0x48;

    // Spustenie logiky a GUI
    // Odovzdávame piny a parametre pre I2C
    ControlLogic logic(PIN_BURNER, PIN_VALVE_OPEN, PIN_VALVE_CLOSE, PIN_THERMOSTAT_IN, i2cBus, i2cAddr);

    MainWindow w(&logic);
    w.show();

    return a.exec();
}
