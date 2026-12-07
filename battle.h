#pragma once
#include <string>
#include "player.h"

// A turn-based fight. Returns true if the hero wins, false if the hero dies.
// name = enemy name, art = enemy drawing, enemy_hp = its health,
// enemy_damage = how much damage the enemy does every turn (always the same).
bool fight(Player& player, const std::string& name, const std::string& art,
           int enemy_hp, int enemy_damage);
