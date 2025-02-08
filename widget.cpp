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
#include "Game/Menus/MultiSettingsMenu.h"

#include "Engine/Menus/SplashScreen.h"

Widget::SceneData Widget::sceneData;

Widget::Widget(unsigned int width, unsigned int height, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    //, pos_x(0)
    //, pos_z(0)
{
    ui->setupUi(this);

    sceneData.width = width;
    sceneData.height = height;

    setFixedSize(sceneData.width, sceneData.height);    
    sceneData.scene = new QGraphicsScene(this);
    sceneData.scene->setSceneRect(0, 0, sceneData.width, sceneData.height);

    QString configPath = "settings.conf";
    sceneData.settings = new QSettings(configPath, QSettings::IniFormat);

    if (!QFile::exists(configPath)) {
        qDebug() << "Fichier de configuration non trouvé, création...";
        sceneData.settings->setValue("splashscreen/path", ":/textures/oui.png");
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

    sceneData.networkManager = new NetworkManager(this);

    sceneData.soundManager = new SoundManager();

    sceneData.soundManager->addSound("water", "../../resources/sounds/water.wav", SoundManager::Effect);
    sceneData.soundManager->addSound("fire", "../../resources/sounds/fire.wav", SoundManager::Effect);
    sceneData.soundManager->addSound("click", "../../resources/sounds/click.wav", SoundManager::Effect);

    sceneData.menuManager = new MenuManager();

    sceneData.menuManager->addMenu("SplashScreen", new SplashScreen());
    sceneData.menuManager->addMenu("MainMenu", new MainMenu());
    sceneData.menuManager->addMenu("SettingsMenu", new SettingsMenu());
    sceneData.menuManager->addMenu("SoundSettingsMenu", new SoundSettingsMenu());
    sceneData.menuManager->addMenu("DisplaySettingsMenu", new DisplaySettingsMenu());
    sceneData.menuManager->addMenu("LanguageSettingsMenu", new LanguageSettingsMenu());
    sceneData.menuManager->addMenu("ControlSettingsMenu", new ControlSettingsMenu());
    sceneData.menuManager->addMenu("SoloSettingsMenu", new SoloSettingsMenu());
    sceneData.menuManager->addMenu("MultiSettingsMenu", new MultiSettingsMenu());

    sceneData.menuManager->switchMenu("SplashScreen");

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

    sceneData.view = new QGraphicsView(sceneData.scene, this);
    sceneData.view->resize(this->size());
    sceneData.view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sceneData.view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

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

Widget::~Widget()
{
    delete ui;
}

/*void Widget::updateTrianglePosition()
{

}*/
