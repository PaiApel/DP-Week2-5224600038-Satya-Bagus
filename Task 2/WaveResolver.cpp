#include "WaveResolver.h"

int WaveResolver::ComputeTotalDamage(const Wave& wave) const {
    return wave.GetEnemyCount() * wave.GetEnemyDamage();
}

bool WaveResolver::PlayerSurvives(const Player& player) const {
    return player.GetHP() > 0;
}
