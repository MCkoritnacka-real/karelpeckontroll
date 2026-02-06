#include "controllogic.h"
#include <wiringPi.h>
#include <QDebug>
#include <cmath>

ControlLogic::ControlLogic(int burnerPin, int openPin, int closePin, int thermostatInPin, QString i2cBus, int i2cAddr, QObject *parent)
    : QObject(parent), m_burnerPin(burnerPin), m_valveOpenPin(openPin), m_valveClosePin(closePin), m_thermostatInPin(thermostatInPin)
{
    adc = new ADS1115(i2cBus, i2cAddr);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &ControlLogic::controlLoop);
    timer->start(5000);

    dbTimer = new QTimer(this);
    connect(dbTimer, &QTimer::timeout, this, &ControlLogic::logLoop);
    dbTimer->start(10000);

    initDatabase();
}

double ControlLogic::readTemperature(AdcChannel channel) {
    // --- DIAGNOSTICKÝ BLOK START ---
            qDebug() << "-----------------------------------------";
    qDebug() << "DIAGNOSTIKA ADS1115 (Raw Data):";

    // Definície masiek (skontroluj, či ich máš v ads1115.h rovnaké)
    quint16 piny[4] = { 0x4000, 0x5000, 0x6000, 0x7000 };
    QString mena[4] = { "A0 (T1)", "A1 (T2)", "A2 (TOUT)", "A3 (T3)" };

    for (int i = 0; i < 4; i++) {
        double rawV = adc->ADC_Read(piny[i]);
        qDebug() << mena[i] << " Napätie:" << rawV << "V";

        // Ak chceš vidieť, či sú hodnoty rovnaké (skrat)
        QThread::msleep(50); // Nutná pauza medzi prepínaním kanálov
    }
    qDebug() << "-----------------------------------------";
    // --- DIAGNOSTICKÝ BLOK END ---
    quint16 config;
    double offset = 0.0;
    double r_upper_specific = 3267.0; // Predvolená hodnota (cca 3.3k)
    bool is33kSensor = false;

    switch(channel) {
    case CHANNEL_T1:
        config = adc->Ch1SingleEnded;
        r_upper_specific = 33000.0; // Skontroluj, či tu máš 3k3
        offset = 55.0;
        break;
    case CHANNEL_T2:
        config = adc->Ch2SingleEnded;
        r_upper_specific = 3300.0; // Doplň presnú hodnotu, ak je iná
        offset = 80.0;
        break;
    case CHANNEL_TOUT:
        config = adc->Ch3SingleEnded;
        r_upper_specific = 3300.0;
        offset = 955.0;
        break;
    case CHANNEL_T3:
        config = adc->Ch4SingleEnded;
        // TU POZOR: Ak si na A3 dal horný rezistor 33k (33000)
        r_upper_specific = 3000.0;
        offset = 5.0;
        break;
    default:
        config = adc->Ch1SingleEnded;
    }

    double voltage = adc->ADC_Read(config);
    QThread::msleep(30);

    const double V_SOURCE = 3.3;

    if (voltage < 0.005) return -99.9; // Ochrana (0V znamená chybu zapojenia)

    // Výpočet odporu snímača s použitím ŠPECIFICKÉHO horného rezistora
    double r_actual = (voltage * r_upper_specific) / (V_SOURCE - voltage);

    if (is33kSensor) {
        // Vráti hodnotu v kOhm pre 33k snímač
        return r_actual / 1000.0;
    }

    // Pt1000 prepočet
    double r_corrected = r_actual + offset;
    return (r_corrected - 1000.0) / 3.85;
}

void ControlLogic::controlLoop() {
    thermostatIsActive = (digitalRead(m_thermostatInPin) == LOW);

    // Načítanie teplôt
    accuTemp1_T1 = readTemperature(CHANNEL_T1);
    accuTemp2_T2 = readTemperature(CHANNEL_T2);
    boilerTemp_T3 = readTemperature(CHANNEL_T3);
    circuitOutputTemp = readTemperature(CHANNEL_TOUT);

    // Základná logika horáka
    bool burnerOn = (accuTemp1_T1 < MIN_ACCU_START) && (boilerTemp_T3 < TARGET_BOILER_TEMP);
    digitalWrite(m_burnerPin, burnerOn ? HIGH : LOW);

    emit statusUpdated(accuTemp1_T1, accuTemp2_T2, boilerTemp_T3, circuitOutputTemp,
                       burnerOn, thermostatIsActive, "OK");
}

void ControlLogic::updateSetpoints(double maxBoiler, double maxAccu, double minAccu, double targetOut) {
    TARGET_BOILER_TEMP = maxBoiler;
    MAX_ACCU_STOP = maxAccu;
    MIN_ACCU_START = minAccu;
    TARGET_OUTPUT_TEMP = targetOut;
}

void ControlLogic::logLoop() {
    logDataToDatabase(accuTemp1_T1, accuTemp2_T2, boilerTemp_T3, circuitOutputTemp);
}

bool ControlLogic::initDatabase() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("/var/log/boiler/teploty.sqlite");
    if (!db.open()) return false;
    QSqlQuery q(db);
    return q.exec("CREATE TABLE IF NOT EXISTS readings ("
                  "T_TIMESTAMP DATETIME DEFAULT CURRENT_TIMESTAMP, "
                  "T1 REAL, T2 REAL, T3 REAL, TOUT REAL)");
}

void ControlLogic::logDataToDatabase(double t1, double t2, double t3, double tout) {
    if (!db.isOpen()) return;
    QSqlQuery q(db);
    q.prepare("INSERT INTO readings (T1, T2, T3, TOUT) VALUES (:t1, :t2, :t3, :tout)");
    q.bindValue(":t1", t1); q.bindValue(":t2", t2);
    q.bindValue(":t3", t3); q.bindValue(":tout", tout);
    q.exec();
}
