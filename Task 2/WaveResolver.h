#ifndef WAVE_RESOLVER_H
#define WAVE_RESOLVER_H

#include "Wave.h"
#include "Player.h"

class WaveResolver {
public:
    int ComputeTotalDamage(const Wave& wave) const;
    bool PlayerSurvives(const Player& player) const;
};

#endif
