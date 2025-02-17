#ifndef MAP_H
#define MAP_H

#include <QGraphicsItem>
#include <QString>

struct BSPNode {
    QRect room;
    BSPNode* left = nullptr;
    BSPNode* right = nullptr;
};

struct MapInfo {
    QString filePath;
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

    const QPoint& getBossPosition() { return m_bossPosition; }
    const QPoint& getShopPosition() { return m_shopPosition; }
    const QPoint& getTreasurePosition() { return m_treasurePosition; }

private:
    void generateLevel(int roomMinSize, int roomMaxSize, int mapMinSize, int mapMaxSize);
    void createRoom(int x, int y, int w, int h);
    void createCorridor(int x1, int y1, int x2, int y2, int r1w, int r1h, int r2w, int r2h);
    void adjustCorridor(int x1, int y1, int x2, int y2, int r1w, int r1h, int r2w, int r2h);

    void splitBSP(BSPNode* node, int minSize, QVector<BSPNode*>& leaves);

    QVector<QVector<int>> tileData;
    QVector<QVector<int>> collisionData;
    QVector<QVector<int>> itemData;

    QVector<QVector<int>> m_tileData;
    QVector<QVector<int>> m_collisionData;
    QVector<QVector<int>> m_itemData;

    QSet<QPair<QPoint, QPoint>> connectedRooms;

    MapInfo m_mapInfos;

    QPoint m_playerStartPosition;

    int m_rows;
    int m_cols;

    float m_cellWidth;
    float m_cellHeight;

    QPoint m_bossPosition;
    QPoint m_shopPosition;
    QPoint m_treasurePosition;
};

#endif // MAP_H
