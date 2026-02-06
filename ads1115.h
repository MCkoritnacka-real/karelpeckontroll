#ifndef ADS1115_H
#define ADS1115_H

#include <QString>
#include <QThread>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>

class ADS1115 {
public:
    ADS1115(QString sBus, int iAddress);
    ~ADS1115();
    double ADC_Read(quint16 AIN);

    // Registre kanálov
    const quint16 Ch1SingleEnded = 0x4000; // A0
    const quint16 Ch2SingleEnded = 0x5000; // A1
    const quint16 Ch3SingleEnded = 0x6000; // A2
    const quint16 Ch4SingleEnded = 0x7000; // A3

    // Gain - upravené pre 5V
    const quint16 FS6144 = 0x0000; // Rozsah 6.144V
    const quint16 FS1024 = 0x0600;

    const quint16 SingleShotConversion = 0x0100;
    const quint16 OS_SingleShot = 0x8000;
    const quint16 SPS128 = 0x0080;
    const quint16 COMP_QUE = 0x0003;

private:
    int fd;
    QString i2cBus;
    int ads1115_address;
};

#endif
