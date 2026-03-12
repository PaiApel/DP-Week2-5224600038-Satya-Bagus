#include <iostream>
#include "GameSession.h"
#include "Wave.h"

GameSession::GameSession()
    : player_(100, 5),
      currentWave_(1),
      gameOver_(false) {}

void GameSession::StartGame() {
    std::cout << "=== Wave Defense Game Start ===\n";

    while (!IsGameOver()) {
        std::cout << "\n--- Wave " << currentWave_ << " ---\n";

        PlayerAllocateDefense();
        WaveAttacks(currentWave_);
        currentWave_++;
    }
}

void GameSession::PlayerAllocateDefense() {
    int defenseAllocation = player_.GetDefensePoints();
    player_.AllocateDefense(defenseAllocation);
    std::cout << "Player allocates " << defenseAllocation << " defense points.\n";
}

void GameSession::WaveAttacks(int waveNumber) {
    Wave wave(waveNumber);
    std::cout << "Wave " << waveNumber << ": " << wave.GetEnemyCount() << " enemies attack for " << wave.GetEnemyDamage() << " damage each.\n";

    int totalDamage = resolver_.ComputeTotalDamage(wave);
    std::cout << "Total incoming damage: " << totalDamage << "\n";

    UpdateState(totalDamage);
    CheckOutcome();

    player_.ResetDefense();
}

void GameSession::UpdateState(int damage) {
    player_.TakeDamage(damage);
    std::cout << "Player HP after wave: " << player_.GetHP() << "\n";
}

void GameSession::CheckOutcome() {
    if (!resolver_.PlayerSurvives(player_)) {
        std::cout << "Player has been defeated! Game Over.\n";
        gameOver_ = true;
    } else {
        std::cout << "Player survived the wave!\n";
    }
}

bool GameSession::IsGameOver() const {
    return gameOver_;
}
