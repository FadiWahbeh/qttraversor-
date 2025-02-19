#ifndef DUNGEONPROCEDURALGENERATOR_H
#define DUNGEONPROCEDURALGENERATOR_H

#include <QSet>
#include <QPoint>
#include <QList>
#include <QVector>
#include <QRect>

struct BSPNode {
    QRect room;
    BSPNode* left = nullptr;
    BSPNode* right = nullptr;
};

class DungeonProceduralGenerator {
public:
    DungeonProceduralGenerator();

    void generateDungeon();

    const QVector<QVector<int>>& getTileData();
    const QVector<QVector<int>>& getCollisionData();
    const QVector<QVector<int>>& getItemData();

    const QPoint& getStartPosition();

    const QPoint& getBossPosition();
    const QPoint& getShopPosition();
    const QPoint& getTreasurePosition();

private:
    void splitBSP(BSPNode* node, int minSize, QVector<BSPNode*>& leaves);

    QSet<QPoint> createRoomsRandomly(QVector<QRect> rooms);
    QSet<QPoint> connectRooms(const QVector<QPoint>& roomCenters);
    QPoint findClosestPointTo(QPoint roomCenter, const QVector<QPoint>& roomCenters);
    QPair<QPair<QList<QPoint>, QList<QString>>, QPair<QList<QPoint>, QList<QString>>> generateWalls(QSet<QPoint> floorPositions);
    QSet<QPoint> runRandomWalk(QPoint position);
    QPair<QList<QPoint>, QList<QString>> createBasicWall(QSet<QPoint> basicWallPosition, QSet<QPoint> floorPositions);
    QPair<QList<QPoint>, QList<QString>> createCornerWall(QSet<QPoint> cornerWallPosition, QSet<QPoint> floorPositions);
    QSet<QPoint> findWallsInDirection(QSet<QPoint> floorPositions, QList<QPoint> directionList);
    bool isPointValid(const QPoint& point) const;
    QSet<QPoint> createCorridor(QPoint first, QPoint second);

private:
    QPoint m_startPosition;

    int m_minRoomSize;
    int m_maxRoomSize;
    int m_minDungeonSize;
    int m_maxDungeonSize;
    int m_offset;
    bool m_randomWalkRooms;

    QVector<QVector<int>> m_tileData;
    QVector<QVector<int>> m_collisionData;
    QVector<QVector<int>> m_itemData;

    QPoint m_playerStartPosition;

    QPoint m_bossPosition;
    QPoint m_shopPosition;
    QPoint m_treasurePosition;
};

#endif // DUNGEONPROCEDURALGENERATOR_H
