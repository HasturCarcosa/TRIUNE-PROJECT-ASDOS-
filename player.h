#pragma once
#include <string>


struct Player {
    int hp = 70;
    int max_hp = 100;
    int potions = 3;
    int attack = 10;                
    std::string name = "Hero";      
};
