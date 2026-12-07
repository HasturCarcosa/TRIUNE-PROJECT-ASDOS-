#include <ncurses.h>
#include <iostream>
#include "menu.h"
#include "map.h"
#include "player.h"
#include "ui.h"
using namespace std;

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    start_color();                          
    init_pair(1, COLOR_RED, COLOR_BLACK);   
    init_pair(2, COLOR_YELLOW, COLOR_BLACK);

    if (LINES < 30 || COLS < 82) {
        endwin();
        cout << "Terminal too small. Please enlarge it to at least 82 x 30." << endl;
        return 1;
    }

    if (title_screen()) {
        show_lore();

        Player player;
        ask_name(player);                       
        show_town(player);                      

        
       bool alive = show_pass(player);         
        if (alive) {
            alive = show_fortress(player);      
        }

        if (alive) show_ending();
        else       show_game_over();
    }

    endwin();
    return 0;
}
