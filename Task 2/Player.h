#ifndef PLAYER_H
#define PLAYER_H

class Player {
public:
    Player(int hp, int defensePoints);

    int GetHP() const;
    int GetDefensePoints() const;

    void AllocateDefense(int amount);
    void TakeDamage(int damage);
    void ResetDefense();

private:
    int hp_;
    int defensePoints_;
    int allocatedDefense_;
};

#endif
