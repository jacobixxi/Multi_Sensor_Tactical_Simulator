QT += quick quickcontrols2 network gui core
CONFIG += c++14

# Ensure strict avoidance of post-5.12 APIs during development
DEFINES += QT_DEPRECATED_WARNINGS

TARGET = Simulator
TEMPLATE = app

INCLUDEPATH += $$PWD

SOURCES += \
    main.cpp \
    core/SimulationClock.cpp \
    core/CoordinateEngine.cpp \
    core/RadarEngine.cpp \
    core/SimulationEngine.cpp \
    models/OwnShipModel.cpp \
    models/TrackModel.cpp \
    models/SensorModel.cpp \
    models/BearingModel.cpp \
    models/WeaponModel.cpp \
    configuration/SettingsManager.cpp \
    configuration/ConfigurationManager.cpp \
    protocols/AsterixParser.cpp \
    protocols/NmeaParser.cpp \
    protocols/BinaryMessageParser.cpp \
    communications/UdpReceiver.cpp \
    communications/UdpSender.cpp \
    communications/NetworkManager.cpp \
    communications/ProtocolManager.cpp

HEADERS += \
    core/SimulationClock.h \
    core/CoordinateEngine.h \
    core/RadarEngine.h \
    core/SimulationEngine.h \
    models/OwnShipModel.h \
    models/TrackModel.h \
    models/SensorModel.h \
    models/BearingModel.h \
    models/WeaponModel.h \
    configuration/SettingsManager.h \
    configuration/ConfigurationManager.h \
    protocols/AsterixParser.h \
    protocols/NmeaParser.h \
    protocols/BinaryMessageParser.h \
    communications/UdpReceiver.h \
    communications/UdpSender.h \
    communications/NetworkManager.h \
    communications/ProtocolManager.h

RESOURCES += qml.qrc

DISTFILES += \
    scenarios/littoral_surface_air.json \
    scenarios/asw_subsurface_ambush.json \
    scenarios/strait_intercept_alpha.json
