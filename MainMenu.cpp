#include "MainMenu.h"

#include "MenuManager.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu(QGraphicsScene *scene, MenuManager *menuManager) : Menu(scene, menuManager) {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {
    QColor transparentColor(0, 0, 0, 0);
    QColor grayColor(200, 200, 200, 50);

    settingsButton = new Button("", 0, 0, 50, 50);
    settingsButton->setColors(transparentColor, grayColor, nullptr);
    settingsButton->setTexture(":/textures/engrenage.png");
    addToGroup(settingsButton);

    playButton = new Button("Play", 200, 75, 200, 75);
    playButton->setColors(transparentColor, Qt::darkBlue, Qt::white);
    playButton->setTexture(":/textures/oui.png");
    playButton->setCornerRadius(15);
    addToGroup(playButton);

    aboutButton = new Button("About", 200, 80+75, 200, 75);
    aboutButton->setColors(transparentColor, Qt::darkBlue, Qt::white);
    aboutButton->setTexture(":/textures/oui.png");
    aboutButton->setCornerRadius(15);
    addToGroup(aboutButton);

    exitButton = new Button("Quit", 200, 160+75, 200, 75);
    exitButton->setColors(Qt::blue, Qt::darkBlue, Qt::white);
    exitButton->setTexture(":/textures/oui.png");
    exitButton->setCornerRadius(15);
    addToGroup(exitButton);

/*
    panel = new Panel(50, 50, 200, 100, Qt::blue);
    panel->setColor(Qt::red);
    panel->setTexture(":/textures/grass.png");
    panel->setCornerRadius(15);
    addToGroup(panel);

    title = new Text("Bienvenue", 100, 50, 24);
    addToGroup(title);

    inputField = new TextInput(450, 250, 200, 50);
    inputField->setCornerRadius(10);
    addToGroup(inputField);

    slider = new Slider(450, 200, 200, 20);
    slider->setCornerRadius(10);
    addToGroup(slider);

    checkbox = new Checkbox(40, 40, 10, 250);
    addToGroup(checkbox);

    QStringList options = {"Option 1", "Option 2", "Option 3"};
    dropdown = new DropdownMenu(10, 300, 200, 40, options);
    addToGroup(dropdown);
*/

    QObject::connect(dropdown, &DropdownMenu::optionSelected, [](const QString &option) {
        qDebug() << "Option sélectionnée:" << option;
    });

    QObject::connect(checkbox, &Checkbox::toggled, [](bool checked) {
        qDebug() << "Checkbox toggled:" << (checked ? "Checked" : "Unchecked");
    });

    QObject::connect(slider, &Slider::valueChanged, [](qreal value) {
        qDebug() << "Valeur du slider :" << value;
    });

    QObject::connect(playButton, &Button::clicked, []() {
        qDebug() << "Lancer le jeu";
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        qDebug() << "Ouvrir les paramètres";

        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(exitButton, &Button::clicked, []() {
        qDebug() << "Quitter le jeu";

        QApplication::quit();
    });
}
