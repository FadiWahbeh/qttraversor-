#ifndef MAPINFOSPACKET_H
#define MAPINFOSPACKET_H

#include <QVector>
#include <QPoint>

#include "Game/Trap.h"
#include "Game/Decor.h"

#include "Engine/Network/Packet.h"

class MapDataPacket : public Packet
{
public:
    MapDataPacket(const QString& name = "",
                  const QVector<QString>& playerNames = {},
                  const QVector<QVector<int>>& tileData = {},
                  const QVector<QVector<int>>& collisionData = {},
                  const QVector<TrapInfo>& trapData = {},
                  const QVector<DecorInfo>& decorData = {},
                  const QVector<QPoint>& treasureData = {},
                  const QPoint& bossPosition = QPoint(),
                  const QPoint& playerStart = QPoint(0, 0));

    Type getType() const override { return Packet::Type::MapData; }
    QByteArray serialize() const override;
    bool deserialize(const QByteArray &data) override;

    const qreal& getCols() { return cols; }
    const qreal& getRows() { return rows; }

    const QVector<QVector<int>>& getTileData() const { return tileData; }
    const QVector<QVector<int>>& getCollisionData() const { return collisionData; }

    const QVector<TrapInfo>& getTrapData() const { return trapData; }
    const QVector<DecorInfo>& getDecorData() const { return decorData; }
    const QVector<QPoint>& getTreasureData() const { return treasureData; }

    QPoint getBossPosition() const { return bossPosition; }
    QPoint getPlayerStart() const { return playerStart; }

    const QString& getMapName() { return name; }
    const QVector<QString>& getPlayerNames() { return playerNames; }

private:
    QString name;
    QVector<QString> playerNames;

    QVector<QVector<int>> tileData;
    QVector<QVector<int>> collisionData;

    QVector<TrapInfo> trapData;
    QVector<DecorInfo> decorData;
    QVector<QPoint> treasureData;

    QPoint bossPosition;
    QPoint playerStart;

    qreal cols;
    qreal rows;
};

#endif // MAPINFOSPACKET_H
