#include <QApplication>
#include "mainwindow.h"
#include "utils/SettingsManager.h"
#include <QSurfaceFormat>
#include <QVTKOpenGLNativeWidget.h>
#include <QIcon>
#include <QTranslator>
#include <QLibraryInfo>
#include <QFont>
#include <Standard_Version.hxx>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setWindowIcon(QIcon(":/resources/strecs_icon.png"));

    const QString language = QString::fromStdString(SettingsManager::instance().language());
    QTranslator qtTranslator;
    QTranslator appTranslator;
    if (language == "zh_TW") {
#ifdef _WIN32
        QFont font = app.font();
        font.setFamilies({"Microsoft JhengHei UI", "Segoe UI", font.family()});
        app.setFont(font);
#endif
        const QString qtTranslationsDir = app.applicationDirPath() + "/translations";
        if (qtTranslator.load("qtbase_zh_TW", qtTranslationsDir) ||
            qtTranslator.load("qtbase_zh_TW", QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
            app.installTranslator(&qtTranslator);
        }
        if (appTranslator.load(":/translations/strecs3d_zh_TW.qm")) {
            app.installTranslator(&appTranslator);
        }
    }

    QSurfaceFormat::setDefaultFormat(QVTKOpenGLNativeWidget::defaultFormat());

    MainWindow window;
    window.show();

    return app.exec();
}
