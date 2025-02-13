#include "SoundManager.h"

#include <QDebug>
#include <QUrl>
#include <QFile>

SoundManager::SoundManager(QObject *parent) : QObject(parent), backgroundMusic(new QSoundEffect(this)) {
    categoryVolumes[Music] = 0.5;
    categoryVolumes[Effect] = 0.5;
    categoryVolumes[Game] = 0.5;
}

void SoundManager::addSound(const QString &id, const QString &resourcePath, SoundCategory category) {
    if (!soundMap.contains(id)) {
        QSoundEffect *sound = new QSoundEffect(this);

        sound->setSource(QUrl::fromLocalFile(resourcePath));
        sound->setVolume(categoryVolumes[category]);

        qDebug() << "Trying to load sound: " << resourcePath;
        connect(sound, &QSoundEffect::statusChanged, this, [=]() {
            if (sound->status() == QSoundEffect::Ready) {
                qDebug() << "Sound loaded successfully: " << id;
            } else if (sound->status() == QSoundEffect::Error) {
                qDebug() << "Error loading sound: " << id << " from " << resourcePath;
            }
        });

        soundMap.insert(id, {sound, category});
    }
}

void SoundManager::playSound(const QString &id) {
    if (soundMap.contains(id)) {
        QSoundEffect* sound = soundMap[id].effect;

        qDebug() << "Playing sound:" << id;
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

    if (category == Music && backgroundMusic) {
        backgroundMusic->setVolume(volume);
    }
}

void SoundManager::startBackgroundMusic(const QString &id, const QString &resourcePath) {
    if (currentMusicId == id) {
        qDebug() << "La musique de fond" << id << "est déjà en cours.";
        return;
    }

    if (!QFile::exists(resourcePath)) {
        qWarning() << "Le fichier audio n'existe pas:" << resourcePath;
        return;
    }

    backgroundMusic->setSource(QUrl::fromLocalFile(resourcePath));
    backgroundMusic->setLoopCount(QSoundEffect::Infinite);
    backgroundMusic->setVolume(categoryVolumes[Music]); // Applique le volume de la catégorie "Music"
    backgroundMusic->play();

    currentMusicId = id;

    qDebug() << "Lecture de la musique de fond:" << id;
}

void SoundManager::stopBackgroundMusic() {
    if (backgroundMusic->isPlaying()) {
        backgroundMusic->stop();
        qDebug() << "Arrêt de la musique de fond:" << currentMusicId;
        currentMusicId.clear();
    }
}
