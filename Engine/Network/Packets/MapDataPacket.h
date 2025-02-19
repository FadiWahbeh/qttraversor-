#ifndef MAPINFOSPACKET_H
#define MAPINFOSPACKET_H

#include "Engine/Network/Packet.h"
#include <QVector>
#include <QPoint>

class MapDataPacket : public Packet
{
public:
    MapDataPacket(const QString& name = "", const QVector<QString>& playerNames = {}, int rows = 0, int cols = 0, const QVector<QVector<int>>& tileData = {}, const QVector<QVector<int>>& collisionData = {}, const QPoint& playerStart = QPoint());

    Type getType() const override { return Packet::Type::MapData; }
    QByteArray serialize() const override;
    bool deserialize(const QByteArray &data) override;

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    const QVector<QVector<int>>& getTileData() const { return tileData; }
    const QVector<QVector<int>>& getCollisionData() const { return collisionData; }
    QPoint getPlayerStart() const { return playerStart; }

    const QString& getMapName() { return name; }
    const QVector<QString>& getPlayerNames() { return playerNames; }

private:
    int rows;
    int cols;
    QVector<QVector<int>> tileData;
    QVector<QVector<int>> collisionData;
    QPoint playerStart;

    QString name;
    QVector<QString> playerNames;
};

#endif // MAPINFOSPACKET_H
