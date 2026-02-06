QT += core gui widgets
QT += sql
QT += core gui sql
TARGET = kotol_control
CONFIG += console c++17

# Zdrojové súbory
SOURCES += main.cpp \
           ads1115.cpp \
           controllogic.cpp \
           mainwindow.cpp

# Hlavičkové súbory
HEADERS += controllogic.h \
           ads1115.h \
           mainwindow.h

# Formulárové súbory (GUI)
FORMS += mainwindow.ui

# Pridanie knižnice wiringPi pre GPIO a I2C prístup
# Používame explicitné cesty pre prípad, že linker nevie nájsť knižnicu
LIBS += -L/usr/lib -lwiringPi
# Ak je wiringPiI2C knižnica samostatná, použite: LIBS += -L/usr/lib -lwiringPi -lwiringPiI2C
# Vychádzame z predpokladu, že I2C je v hlavnej libwiringPi
