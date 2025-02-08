#include "SoundManager.h"

#include <QDebug>

SoundManager::SoundManager(QObject *parent) : QObject(parent) {
    categoryVolumes[Music] = 0.5;
    categoryVolumes[Effect] = 0.5;
    categoryVolumes[Game] = 0.5;
}

void SoundManager::addSound(const QString &id, const QString &resourcePath, SoundCategory category) {
    if (!soundMap.contains(id)) {
        QSoundEffect *sound = new QSoundEffect(this);
        sound->setSource(resourcePath);
        sound->setVolume(categoryVolumes[category]);

        if (sound->status() == QSoundEffect::Error) {
            qDebug() << "Error loading sound: " << id;
        } else {
            qDebug() << "Sound loaded successfully: " << id;
        }

        soundMap.insert(id, {sound, category});
    }
}

void SoundManager::playSound(const QString &id) {
    if (soundMap.contains(id)) {
        soundMap[id].effect->play();
    }
}

void SoundManager::setCategoryVolume(SoundCategory category, qreal volume) {
    categoryVolumes[category] = volume;

    for (auto it = soundMap.begin(); it != soundMap.end(); ++it) {
        if (it.value().category == category) {
            it.value().effect->setVolume(volume);
        }
    }
}
