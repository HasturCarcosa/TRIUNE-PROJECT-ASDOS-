#include <ncurses.h>
#include <string>
#include <vector>
#include "map.h"
#include "ui.h"
#include "art.h"
#include "battle.h"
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

const vector<string> STORY_PASS = {
    "The road climbs into the Ash Mountains.",
    "Smoke hangs in the air and the ground is warm under your boots.",
    "",
    "Something small and burning moves between the rocks..."
};

const vector<string> STORY_FORTRESS = {
    "At the top of the volcano stands Morvash's fortress.",
    "Lava glows in every crack of the stone.",
    "",
    "At the gate waits the general, a knight of black iron.",
    "He knows you are Tarkhon's vessel, and he draws his sword."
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



bool show_pass(Player& player) {
    draw_map(ART_PASS, player);
    narrate("ASH MOUNTAIN PASS", STORY_PASS);

    bool imp_alive = true;

    while (true) {
        if (imp_alive) {
            int choice = choose({"Fight the fire imp", "Drink potion"}, 26);
            if (choice == 0) {
                bool won = fight(player, "Fire Imp", ART_IMP, 40, 4);
                if (!won) return false;         
                imp_alive = false;
                draw_map(ART_PASS, player);
                narrate("ASH MOUNTAIN PASS", {"The imp bursts into ash.",
                                              "The road to the volcano is open."});
            } else {
                drink_potion(player);
            }
        } else {
            int choice = choose({"Next map", "Drink potion"}, 26);
            if (choice == 0) return true;       
            drink_potion(player);
        }
        draw_map(ART_PASS, player);
    }
}



bool show_fortress(Player& player) {
    draw_map(ART_FORTRESS, player);
    narrate("VOLCANO FORTRESS", STORY_FORTRESS);

    while (true) {
        int choice = choose({"Face the general", "Drink potion"}, 26);
        if (choice == 0) {
            return fight(player, "Dark General", ART_GENERAL, 100, 6);
        }
        drink_potion(player);
        draw_map(ART_FORTRESS, player);
    }
}
