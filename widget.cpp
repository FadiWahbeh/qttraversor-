#include "widget.h"
#include "ui_widget.h"

#include <iostream>
#include <QTranslator>
#include <QLocale>
#include <QFile>

#include "Game/Menus/MainMenu.h"
#include "Game/Menus/SettingsMenu.h"
#include "Game/Menus/SoundSettingsMenu.h"
#include "Game/Menus/DisplaySettingsMenu.h"
#include "Game/Menus/LanguageSettingsMenu.h"
#include "Game/Menus/ControlSettingsMenu.h"
#include "Game/Menus/SoloSettingsMenu.h"
#include "Game/Menus/SoloGameMenu.h"
#include "Game/Menus/MultiSettingsMenu.h"
#include "Game/Menus/GameMenu.h"
#include "Game/Menus/PauseMenu.h"
#include "Game/Menus/SaveMenu.h"
#include "Game/Menus/LoadMenu.h"

#include "Engine/Menus/SplashScreen.h"

Widget::SceneData Widget::sceneData;

Widget::Widget(unsigned int width, unsigned int height, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    //setWindowFlags(windowFlags() | Qt::WindowMaximizeButtonHint);

    sceneData.widget = this;

    sceneData.width = width;
    sceneData.height = height;

    //setFixedSize(sceneData.width, sceneData.height);
    sceneData.scene = new QGraphicsScene(this);
    sceneData.scene->setSceneRect(0, 0, sceneData.width, sceneData.height);

    sceneData.view = new QGraphicsView(sceneData.scene, this);
    sceneData.view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sceneData.view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //sceneData.view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    //sceneData.view->translate(sceneData.view->width() / 2, sceneData.view->height() / 2);

    QString configPath = "settings.conf";
    sceneData.settings = new QSettings(configPath, QSettings::IniFormat);

    if (!QFile::exists(configPath)) {
        qDebug() << "Fichier de configuration non trouvé, création...";
        sceneData.settings->setValue("splashscreen/path", ":/textures/splash_screen.png");
        sceneData.settings->setValue("application/fullscreen", false);
        sceneData.settings->setValue("application/resolution", "720x480");
        sceneData.settings->sync();
    }

    /*QPixmap tex("/textures/texture.png");

    rect = sceneData.scene->addRect(0, 0, 100, 100);
    QBrush brush(tex);
    brush.setTransform(QTransform().scale(rect->rect().width() / tex.width(),
                                          rect->rect().height() / tex.height()));
    rect->setBrush(brush);
    rect->setPen(QPen(Qt::black, 2));
    rect->setPos(pos_x, pos_z);

    gridGroup = new QGraphicsItemGroup();
    sceneData.scene->addItem(gridGroup);

    loadTextures();

    grid = {
        {CellType::Grass, CellType::Grass, CellType::Water, CellType::Water, CellType::Water, CellType::Water},
        {CellType::Wall, CellType::Empty, CellType::Grass, CellType::Water, CellType::Water, CellType::Water},
        {CellType::Water, CellType::Wall, CellType::Empty, CellType::Water, CellType::Water, CellType::Water},
        {CellType::Water, CellType::Wall, CellType::Empty, CellType::Water, CellType::Water, CellType::Water},
        {CellType::Water, CellType::Wall, CellType::Empty, CellType::Water, CellType::Water, CellType::Water},
        {CellType::Water, CellType::Wall, CellType::Empty, CellType::Water, CellType::Water, CellType::Water}
    };

    updateGrid(grid);*/

    /////////////////////////////////////////////////////

    sceneData.resolutions.insert("720x480", qMakePair(720, 480));
    sceneData.resolutions.insert("1280x720", qMakePair(1280, 720));
    sceneData.resolutions.insert("1920x1080", qMakePair(1920, 1080));
    sceneData.resolutions.insert("2560x1440", qMakePair(2560, 1440));

    sceneData.networkManager = new NetworkManager(this);

    sceneData.soundManager = new SoundManager();

    sceneData.soundManager->addSound("water", "../../resources/sounds/water.wav", SoundManager::Effect);
    sceneData.soundManager->addSound("fire", "../../resources/sounds/fire.wav", SoundManager::Effect);
    sceneData.soundManager->addSound("click", "../../resources/sounds/click.wav", SoundManager::Effect);

    sceneData.soundManager->addSound("beep", "../../resources/sounds/beep.wav", SoundManager::Effect);

    sceneData.soundManager->addSound("engrenage", "../../resources/sounds/engrenage.wav", SoundManager::Effect);
    sceneData.soundManager->addSound("rclick", "../../resources/sounds/rclick.wav", SoundManager::Effect);
    sceneData.soundManager->addSound("start", "../../resources/sounds/game_start.wav", SoundManager::Effect);

    //sceneData.soundManager->startBackgroundMusic("background", "../../resources/sounds/background.wav");


    sceneData.menuManager = new MenuManager();

    sceneData.menuManager->addMenu("SplashScreen", new SplashScreen());
    sceneData.menuManager->addMenu("MainMenu", new MainMenu());
    sceneData.menuManager->addMenu("SettingsMenu", new SettingsMenu());
    sceneData.menuManager->addMenu("SoundSettingsMenu", new SoundSettingsMenu());
    sceneData.menuManager->addMenu("DisplaySettingsMenu", new DisplaySettingsMenu());
    sceneData.menuManager->addMenu("LanguageSettingsMenu", new LanguageSettingsMenu());
    sceneData.menuManager->addMenu("ControlSettingsMenu", new ControlSettingsMenu());
    sceneData.menuManager->addMenu("SoloSettingsMenu", new SoloSettingsMenu());
    sceneData.menuManager->addMenu("SoloGameMenu", new SoloGameMenu());
    sceneData.menuManager->addMenu("MultiSettingsMenu", new MultiSettingsMenu());
    sceneData.menuManager->addMenu("GameMenu", new GameMenu());
    sceneData.menuManager->addMenu("PauseMenu", new PauseMenu());
    sceneData.menuManager->addMenu("SaveMenu", new SaveMenu());
    sceneData.menuManager->addMenu("LoadMenu", new LoadMenu());

    //sceneData.menuManager->switchMenu("SplashScreen");
    sceneData.menuManager->switchMenu("PauseMenu");

    //sceneData.menuManager->switchMenu("DisplaySettingsMenu");

    setResolution(Widget::sceneData.settings->value("application/fullscreen", false).toBool(), Widget::sceneData.settings->value("application/resolution", "720x480").toString());

    sceneData.game = new Game();

    //sceneData.soundManager.playSound("explosion");
    //sceneData.soundManager.playSound("npc_talk");

    /*button = new Button("Click Me");
    button->setPos(100, 125);
    button->setColors(Qt::blue, Qt::darkBlue, Qt::white);

    QObject::connect(button, &Button::clicked, []() {
        qDebug() << "Bouton cliqué !";

        sceneData.menuManager->switchMenu("MainMenu");
    });

    sceneData.scene->addItem(button);*/

    /////////////////////////////////////////////////////

    sceneData.view->resize(this->size());
    sceneData.view->show();

    //timer = new QTimer(this);
    //connect(timer, &QTimer::timeout, this, &Widget::updateTrianglePosition);
    //timer->start(100);

    changeLanguage("fr_FR");
}

void Widget::changeLanguage(const QString &languageCode) {
    static QTranslator translator;
    QApplication::removeTranslator(&translator);

    if (translator.load(":/translations/" + languageCode + ".qm")) {
        QApplication::installTranslator(&translator);
        qDebug() << "Langue changée en" << languageCode;
    }
}

void Widget::setResolution(bool fullscreen, const QString &resolution) {
    if (!sceneData.resolutions.contains(resolution)) {
        qWarning() << "Résolution non reconnue:" << resolution;
        return;
    }

    QPair<int, int> newSize = sceneData.resolutions[resolution];
    QSize currentSize = sceneData.widget->size();
    bool isCurrentlyFullscreen = sceneData.widget->isFullScreen();

    if (isCurrentlyFullscreen != fullscreen) {
        if (fullscreen) {
            sceneData.widget->showFullScreen();
        } else {
            sceneData.widget->showNormal();
        }

        sceneData.settings->setValue("application/fullscreen", fullscreen);
    }

    if (currentSize.width() != newSize.first || currentSize.height() != newSize.second) {
        sceneData.widget->setFixedSize(newSize.first, newSize.second); // setFixedSize or resize
        sceneData.width = newSize.first;
        sceneData.height = newSize.second;

        sceneData.settings->setValue("application/resolution", resolution);

        sceneData.menuManager->resizeMenu();
    }
}

Widget::~Widget()
{
    delete ui;
}

/*void Widget::updateTrianglePosition()
{

}*/
