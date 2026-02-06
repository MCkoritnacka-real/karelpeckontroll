#include "ads1115.h"

ADS1115::ADS1115(QString sBus, int iAddress) : fd(-1), i2cBus(sBus), ads1115_address(iAddress) {
    fd = open(i2cBus.toLatin1(), O_RDWR);
    if (fd >= 0) {
        ioctl(fd, I2C_SLAVE, ads1115_address);
    }
}

ADS1115::~ADS1115() {
    if (fd >= 0) close(fd);
}

double ADS1115::ADC_Read(quint16 AIN) {
    if (fd < 0) return -1.0;

    quint16 configValue = AIN | FS6144 | SPS128 | SingleShotConversion | OS_SingleShot | COMP_QUE;
    unsigned char buffer[3];
    buffer[0] = 0x01; // Config register
    buffer[1] = (configValue >> 8) & 0xFF;
    buffer[2] = configValue & 0xFF;

    if (write(fd, buffer, 3) != 3) return -1.0;

    QThread::msleep(20); // Čas na prevod

    buffer[0] = 0x00; // Conversion register
    write(fd, buffer, 1);
    if (read(fd, buffer, 2) != 2) return -1.0;

    int16_t res = (buffer[0] << 8) | buffer[1];
    return (double)res * (6.144 / 32768.0);
}
