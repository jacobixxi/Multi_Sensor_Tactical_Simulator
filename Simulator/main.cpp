#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

#include "communications/NetworkManager.h"
#include "communications/ProtocolManager.h"
#include "configuration/ConfigurationManager.h"
#include "configuration/SettingsManager.h"
#include "core/RadarEngine.h"
#include "core/SimulationClock.h"
#include "core/SimulationEngine.h"
#include "models/BearingModel.h"
#include "models/OwnShipModel.h"
#include "models/SensorModel.h"
#include "models/TrackModel.h"
#include "models/WeaponModel.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setOrganizationName(QStringLiteral("TacticalSim"));
    QCoreApplication::setApplicationName(QStringLiteral("Simulator"));

    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle(QStringLiteral("Fusion"));

    SimulationEngine simEngine;

    QQmlApplicationEngine engine;
    QQmlContext *ctx = engine.rootContext();
    ctx->setContextProperty(QStringLiteral("simEngine"), &simEngine);
    ctx->setContextProperty(QStringLiteral("simClock"), simEngine.clock());
    ctx->setContextProperty(QStringLiteral("radarEngine"), simEngine.radar());
    ctx->setContextProperty(QStringLiteral("ownShipModel"), simEngine.ownShip());
    ctx->setContextProperty(QStringLiteral("trackModel"), simEngine.tracks());
    ctx->setContextProperty(QStringLiteral("sensorModel"), simEngine.sensors());
    ctx->setContextProperty(QStringLiteral("bearingModel"), simEngine.bearings());
    ctx->setContextProperty(QStringLiteral("weaponModel"), simEngine.weapons());
    ctx->setContextProperty(QStringLiteral("settingsManager"), simEngine.settings());
    ctx->setContextProperty(QStringLiteral("configManager"), simEngine.configuration());
    ctx->setContextProperty(QStringLiteral("networkManager"), simEngine.network());
    ctx->setContextProperty(QStringLiteral("protocolManager"), simEngine.protocols());

    const QUrl url(QStringLiteral("qrc:/qml/Main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    engine.load(url);
    return app.exec();
}
