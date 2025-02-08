#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include "Engine/Menus/Menu.h"
#include "Engine/Widgets/Panel.h"

#include <QObject>

class SplashScreen : public QObject, public Menu {
    Q_OBJECT

public:
    explicit SplashScreen();
    void setup() override;

private slots:
    void onTimeout();

private:
    Panel *splashScreen;
};

#endif // SPLASHSCREEN_H
