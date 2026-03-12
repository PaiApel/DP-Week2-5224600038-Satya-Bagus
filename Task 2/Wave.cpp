#include "Wave.h"

Wave::Wave(int waveNumber)
    : waveNumber_(waveNumber),
      enemyCount_(waveNumber * 2),
      enemyDamage_(waveNumber * 3) {}

int Wave::GetEnemyCount() const {
    return enemyCount_;
}

int Wave::GetEnemyDamage() const {
    return enemyDamage_;
}

int Wave::GetWaveNumber() const {
    return waveNumber_;
}
