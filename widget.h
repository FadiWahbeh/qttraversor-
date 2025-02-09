#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>

#include <QGraphicsRectItem>
#include <QPixmap>

#include <QLabel>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QSettings>
#include <QMap>

#include "Engine/Menus/MenuManager.h"
#include "Engine/Sounds/SoundManager.h"
#include "Engine/Network/NetworkManager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    struct SceneData
    {
        QGraphicsScene *scene;
        QGraphicsView *view;
        MenuManager *menuManager;
        SoundManager *soundManager;
        QSettings *settings;
        NetworkManager *networkManager;

        unsigned int width;
        unsigned int height;

        QMap<QString, QPair<int, int>> resolutions;

        Widget* widget;
    };
    static SceneData sceneData;

public:
    Widget(unsigned int width, unsigned int height, QWidget *parent = nullptr);
    ~Widget();

    void changeLanguage(const QString &languageCode);

    static void setResolution(bool fullscreen, const QString &resolution);

    /*enum class CellType {
        Empty,
        Grass,
        Water,
        Wall
    };

    QMap<CellType, QPixmap> textures;

    void loadTextures() {
        textures[CellType::Empty] = QPixmap(":/textures/water.png");
        textures[CellType::Grass] = QPixmap(":/textures/grass.png");
        textures[CellType::Water] = QPixmap(":/textures/water.png");
        textures[CellType::Wall] = QPixmap(":/textures/wall.png");
    }

    void updateGrid(const QVector<QVector<CellType>> &grid) {
        for (QGraphicsItem *item : gridGroup->childItems()) {
            sceneData.scene->removeItem(item);
            delete item;
        }

        int rows = grid.size();
        int cols = grid[0].size();
        qreal cellWidth = sceneData.scene->width() / cols;
        qreal cellHeight = sceneData.scene->height() / rows;

        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < cols; ++col) {
                CellType cellType = grid[row][col];

                QGraphicsRectItem *cell = new QGraphicsRectItem(col * cellWidth, row * cellHeight, cellWidth, cellHeight);

                QPixmap texture = textures[cellType];
                QBrush brush(texture);
                brush.setTransform(QTransform().scale(cellWidth / texture.width(), cellHeight / texture.height()));
                cell->setBrush(brush);
                cell->setPen(Qt::NoPen);

                gridGroup->addToGroup(cell);
            }
        }
    }*/

    //void updateTrianglePosition();

    void resizeEvent(QResizeEvent* event) override {
        QWidget::resizeEvent(event);

        int newWidth = event->size().width();
        int newHeight = event->size().height();
        sceneData.view->setGeometry(0, 0, newWidth, newHeight);
        sceneData.scene->setSceneRect(0, 0, newWidth, newHeight);

        //updateGrid(grid);
    }

    /*void keyPressEvent(QKeyEvent *event) override {
        QString keyText = event->text();
        QLabel *label = new QLabel(keyText, this);
        label->setGeometry(10, 10, 100, 30);

        if (event->key() == Qt::Key_Z) {
            QLabel *label = new QLabel("La touche 'A' a été pressée !", this);
            label->setGeometry(10, 30, 200, 30);
            pos_z -= 2;
            rect->setPos(pos_x, pos_z);
        }

        if (event->key() == Qt::Key_S) {
            pos_z += 2;
            rect->setPos(pos_x, pos_z);
        }

        if (event->key() == Qt::Key_Q) {
            pos_x -= 2;
            rect->setPos(pos_x, pos_z);
        }

        if (event->key() == Qt::Key_D) {
            pos_x += 2;
            rect->setPos(pos_x, pos_z);
        }

        event->accept();
    }*/

private:
    Ui::Widget *ui;

    //QTimer *timer;

    //QGraphicsRectItem *rect;

    //double pos_x;
    //double pos_z;

    //Button* button;

    //QVector<QVector<CellType>> grid;

    //QGraphicsItemGroup *gridGroup;
};
#endif // WIDGET_H
