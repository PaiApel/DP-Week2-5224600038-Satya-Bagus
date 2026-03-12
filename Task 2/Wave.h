#ifndef WAVE_H
#define WAVE_H

class Wave {
public:
    Wave(int waveNumber);

    int GetEnemyCount() const;
    int GetEnemyDamage() const;
    int GetWaveNumber() const;

private:
    int waveNumber_;
    int enemyCount_;
    int enemyDamage_;
};

#endif
