#include "widget.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "QTraversor_" + QLocale(locale).name() + ".qm";
        qDebug() << baseName;
        if (translator.load(":/translations/" + baseName)) {
            a.installTranslator(&translator);
            qDebug() << "OKKKK";
            break;
        }
    }

    Widget w(720, 480);
    w.show();

    return a.exec();
}
