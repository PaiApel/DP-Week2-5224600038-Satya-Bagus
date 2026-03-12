#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "Player.h"
#include "WaveResolver.h"

class GameSession {
public:
    GameSession();
    void StartGame();

private:
    void PlayerAllocateDefense();
    void WaveAttacks(int waveNumber);
    void UpdateState(int damage);
    void CheckOutcome();
    bool IsGameOver() const;

    Player player_;
    WaveResolver resolver_;
    int currentWave_;
    bool gameOver_;
};

#endif
