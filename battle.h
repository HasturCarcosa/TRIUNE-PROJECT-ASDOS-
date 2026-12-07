#pragma once
#include <string>
#include "player.h"


bool fight(Player& player, const std::string& name, const std::string& art,
           int enemy_hp, int enemy_damage);
