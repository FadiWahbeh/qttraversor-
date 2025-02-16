#ifndef MAP_H
#define MAP_H

#include <QGraphicsItem>
#include <QString>

struct MapInfo {
    QString filePath;
    QString collisionFilePath;
    QVector<QPixmap> textures;
    bool procedural;
};

class Map : public QGraphicsItem {
public:
    Map(const MapInfo &infos, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    int getCellWidth() { return m_cellWidth; }
    int getCellHeight() { return m_cellHeight; }

    void loadLevel();
    void loadLevel(const QVector<QVector<int>>& tileData, const QVector<QVector<int>>& collisionData, const QPoint& playerStart);

    bool canMoveTo(int x, int y);

    QPoint getPlayerStartPosition() { return m_playerStartPosition; }

    const QVector<QVector<int>>& getTileData() { return m_tileData; }
    const QVector<QVector<int>>& getCollisionData() { return m_collisionData; }
    const MapInfo& getMapInfos() { return m_mapInfos; }

private:
    void generateLevel(int roomCount, int roomMinSize, int roomMaxSize, int mapMinSize, int mapMaxSize);
    void createRoom(int x, int y, int w, int h);
    void createCorridor(int x1, int y1, int x2, int y2);

    QString m_levelPath;

    QVector<QVector<int>> m_tileData;
    QVector<QVector<int>> m_collisionData;

    MapInfo m_mapInfos;

    QPoint m_playerStartPosition;

    int m_rows;
    int m_cols;

    int m_cellWidth;
    int m_cellHeight;
};

#endif // MAP_H
