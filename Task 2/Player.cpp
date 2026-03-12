#include "Player.h"

Player::Player(int hp, int defensePoints)
    : hp_(hp), defensePoints_(defensePoints), allocatedDefense_(0) {}

int Player::GetHP() const {
    return hp_;
}

int Player::GetDefensePoints() const {
    return defensePoints_;
}

void Player::AllocateDefense(int amount) {
    allocatedDefense_ = amount;
}

void Player::TakeDamage(int damage) {
    int reduced = damage - allocatedDefense_;
    if (reduced < 0) {
        reduced = 0;
    }
    hp_ -= reduced;
}

void Player::ResetDefense() {
    allocatedDefense_ = 0;
}
