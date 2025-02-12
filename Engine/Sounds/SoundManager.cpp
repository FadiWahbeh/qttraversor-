#include "SoundManager.h"

#include <QDebug>
#include <QUrl>

SoundManager::SoundManager(QObject *parent) : QObject(parent) {
    categoryVolumes[Music] = 0.5;
    categoryVolumes[Effect] = 0.5;
    categoryVolumes[Game] = 0.5;
}

void SoundManager::addSound(const QString &id, const QString &resourcePath, SoundCategory category) {
    if (!soundMap.contains(id)) {
        QSoundEffect *sound = new QSoundEffect(this);

        // Utilisation de QUrl pour les chemins locaux ou QRC
        sound->setSource(QUrl::fromLocalFile(resourcePath));
        // Si le fichier est dans resources.qrc
        // sound->setSource(QUrl("qrc" + resourcePath));

        sound->setVolume(categoryVolumes[category]);

        // Debug pour vérifier le statut de chargement
        qDebug() << "Trying to load sound: " << resourcePath;
        connect(sound, &QSoundEffect::statusChanged, this, [=]() {
            if (sound->status() == QSoundEffect::Ready) {
                qDebug() << "Sound loaded successfully: " << id;
            } else if (sound->status() == QSoundEffect::Error) {
                qDebug() << "Error loading sound: " << id << " from " << resourcePath;
            }
        });

        if (sound->status() == QSoundEffect::Error) {
            qDebug() << "Error loading sound: " << id;
        }

        soundMap.insert(id, {sound, category});
    }
}

void SoundManager::playSound(const QString &id) {
    if (soundMap.contains(id)) {
        QSoundEffect* sound = soundMap[id].effect;

        qDebug() << "Playing sound:" << id;
        qDebug() << "Sound status:" << sound->status();
        qDebug() << "Sound volume:" << sound->volume();

        // Vérifier que le son est prêt avant de jouer
        if (sound->status() == QSoundEffect::Ready) {
            sound->play();
        } else {
            qDebug() << "Sound is not ready yet!";
        }
    } else {
        qDebug() << "Sound ID not found:" << id;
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
