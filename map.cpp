#include <ncurses.h>
#include <string>
#include <vector>
#include "map.h"
#include "ui.h"
#include "art.h"
using namespace std;



const vector<string> STORY_TOWN = {
    "Emberfall was a quiet town, and you were nobody special.",
    "Just an ordinary man living an ordinary life.",
    "",
    "Then, one night, Tarkhon, the god of fire, spoke in your dream.",
    "He chose you as his vessel, because Morvash will soon rise again.",
    "",
    "One of Morvash's generals is now marching on your town.",
    "You must stop him and save your people.",
    "",
    "You wake up, and the warmth of fire still burns in your hands."
};


void draw_map(const string& art, Player& player) {
    clear();
    mvprintw(0, 0, "%s", art.c_str());
    draw_hp(25, player.name, player.hp, player.max_hp);
    mvprintw(25, 40, "Potions: %d", player.potions);
    refresh();
}


void drink_potion(Player& player) {
    if (player.potions == 0) {
        narrate("POTION", {"You have no potions left."});
    } else if (player.hp == player.max_hp) {
        narrate("POTION", {"Your health is already full."});
    } else {
        player.potions--;
        player.hp = player.hp + 30;
        if (player.hp > player.max_hp) player.hp = player.max_hp;
        narrate("POTION", {"You drink a potion and recover 30 HP."});
    }
}



void show_town(Player& player) {
    draw_map(ART_TOWN, player);
    narrate("THE NARRATOR", STORY_TOWN);

    while (true) {
        int choice = choose({"Next map", "Drink potion"}, 26);
        if (choice == 0) return;                
        drink_potion(player);
        draw_map(ART_TOWN, player);             
    }
}
