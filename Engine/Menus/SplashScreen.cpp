#include "SplashScreen.h"

#include "widget.h"

#include <QTimer>

SplashScreen::SplashScreen() : Menu() {
    setup();
}

void SplashScreen::setup()
{
    splashScreen = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    splashScreen->setTexture(":/textures/oui.png");
    addToGroup(splashScreen);

    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &SplashScreen::onTimeout);
    timer->start(3000);
}

void SplashScreen::onTimeout()
{
    Widget::sceneData.menuManager->switchMenu("MainMenu");
}
