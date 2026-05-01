#include "mainwindow.h"

#include <QApplication>

#include <QSettings>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QSettings *settings = new QSettings(QCoreApplication::applicationDirPath().append("/AppConfig.ini"), QSettings::IniFormat);
    QFont appFont;
    appFont.setFamily(settings->value("/UIDetails/FontFamily").toString());
    appFont.insertSubstitution(settings->value("/UIDetails/FontFamily").toString(), settings->value("/UIDetails/RegionFontFamily").toString());
    appFont.setPointSize(settings->value("/UIDetails/FontSize").toInt());
    a.setFont(appFont);
    a.setStyle("plastique");

    MainWindow w;
    w.showMaximized();
    return a.exec();
}
