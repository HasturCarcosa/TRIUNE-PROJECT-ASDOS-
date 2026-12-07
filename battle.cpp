#include <ncurses.h>
#include "battle.h"
#include "ui.h"
using namespace std;

bool fight(Player& player, const string& name, const string& art,
           int enemy_hp, int enemy_damage) {
    int enemy_max = enemy_hp;

  
    while (player.hp > 0 && enemy_hp > 0) {

       
        clear();
        mvprintw(0, 0, "%s", art.c_str());
        draw_line(12);
        draw_hp(13, name, enemy_hp, enemy_max);
        draw_hp(14, player.name, player.hp, player.max_hp);
        mvprintw(15, 2, "Potions: %d", player.potions);
        refresh();

       
        int choice = choose({"Attack", "Defend", "Drink potion"}, 20);
        bool defending = false;

     
        if (choice == 0) {                                  
            int damage = player.attack;                     
            enemy_hp = enemy_hp - damage;
            mvprintw(17, 2, "You hit the %s for %d damage!", name.c_str(), damage);
        } else if (choice == 1) {                           
            defending = true;
            mvprintw(17, 2, "You raise your guard. Damage is halved this turn.");
        } else if (player.potions > 0) {                    
            player.potions--;
            player.hp = player.hp + 30;
            if (player.hp > player.max_hp) player.hp = player.max_hp;
            mvprintw(17, 2, "You drink a potion and recover 30 HP.");
        } else {
            mvprintw(17, 2, "No potions left! You lose your turn.");
        }

        
        if (enemy_hp > 0) {
            int damage = enemy_damage;
            if (defending) damage = damage / 2;
            player.hp = player.hp - damage;
            mvprintw(18, 2, "The %s hits you for %d damage!", name.c_str(), damage);
        }

        
        center(24, "[ Press ENTER ]");
        refresh();
        while (!is_enter(getch())) {
        }
    }

    return player.hp > 0;       
}
