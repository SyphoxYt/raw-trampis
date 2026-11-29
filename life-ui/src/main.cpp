#include "LifeBackend.hpp"
#include "WindowBlur.hpp"

#include <QCommandLineParser>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QMutex>
#include <QMutexLocker>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QStandardPaths>
#include <QTextStream>

namespace {
    QMutex g_logMutex;
    QString g_logFilePath;

    void lifeMessageHandler(QtMsgType type, const QMessageLogContext&, const QString& msg) {
        if (type == QtDebugMsg) return;
        QMutexLocker lock(&g_logMutex);
        if (g_logFilePath.isEmpty()) return;
        QFile f(g_logFilePath);
        if (f.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&f);
            out << QDateTime::currentDateTime().toString(Qt::ISODate) << " ";
            switch (type) {
                case QtWarningMsg: out << "[WARN] "; break;
                case QtCriticalMsg: out << "[CRIT] "; break;
                case QtFatalMsg: out << "[FATAL] "; break;
                default: out << "[INFO] "; break;
            }
            out << msg << "\n";
        }
    }
}

int main(int argc, char* argv[]) {
    QQuickStyle::setStyle("Basic");
    QGuiApplication app(argc, argv);
    app.setOrganizationName("RawTrampis");
    app.setApplicationName("RawTrampisLife");
    app.setQuitOnLastWindowClosed(false);

    QCommandLineParser parser;
    QCommandLineOption dataOpt("data", "Path to rawtrampis_life.json", "path");
    QCommandLineOption showOpt("show", "Show dashboard immediately");
    parser.addOption(dataOpt);
    parser.addOption(showOpt);
    parser.process(app);

    QString dataPath = parser.value(dataOpt);
    if (dataPath.isEmpty()) {
        dataPath = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
            + "/GeometryDash/geode/mods/rawtrampis.mod/rawtrampis_life.json";
    }

    QFileInfo dataInfo(dataPath);
    QDir().mkpath(dataInfo.absolutePath());
    g_logFilePath = dataInfo.absolutePath() + "/rawtrampis_life_ui.log";
    qInstallMessageHandler(lifeMessageHandler);

    lifeui::LifeBackend backend(dataPath);
    backend.startIpcServer();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("LifeBackend", &backend);

    const QUrl url(QStringLiteral("qrc:/qt/qml/RawTrampis/Life/qml/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [&](QObject* obj, const QUrl& objUrl) {
            if (!obj && url == objUrl) {
                QCoreApplication::exit(-1);
                return;
            }
            if (auto* win = qobject_cast<QWindow*>(obj)) {
                backend.attachWindow(win);
                if (parser.isSet(showOpt)) {
                    QMetaObject::invokeMethod(obj, "openDashboard");
                }
            }
        },
        Qt::QueuedConnection
    );

    QObject::connect(&backend, &lifeui::LifeBackend::quitRequested, &app, &QCoreApplication::quit);

    engine.load(url);
    return app.exec();
}
