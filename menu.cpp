#include <ncurses.h>
#include "menu.h"
#include "ui.h"
#include <string>
#include <vector>
using namespace std;

bool title_screen() {
    int selected = 0;

    while (true) {
        clear();
        center(3, "      (A)      ");
        center(4, "      / \\      ");
        center(5, "     /   \\     ");
        center(6, "    /     \\    ");
        center(7, "(M)---------(T)");

        attron(A_BOLD | COLOR_PAIR(2));     
        center(10, "TRIUNE");
        attroff(A_BOLD | COLOR_PAIR(2));

        center(14, selected == 0 ? "> PLAY <" : "  PLAY  ");
        center(16, selected == 1 ? "> QUIT <" : "  QUIT  ");
        center(20, "UP / DOWN : move     ENTER : select");
        refresh();

        int ch = getch();
        if (ch == KEY_UP)        selected = 0;
        else if (ch == KEY_DOWN) selected = 1;
        else if (is_enter(ch))   return selected == 0;
    }
}

const vector<vector<string>> LORE = {
    { "Let me tell you how the world was made..." },
    { "Long ago, there were only three gods in the universe:",
      "",
      "Morvash, the primordial god of darkness and death;",
      "Tarkhon, the primordial god of fire and courage;",
      "Aelira, the primordial goddess of life and justice.",
      "",
      "Together, they created the world." },
    { "But one day, Morvash decided to end all life.",
      "He saw only suffering among the living,",
      "so he chose a human to be his vessel",
      "and began his plan." },
    { "Tarkhon and Aelira refused to let life end,",
      "so they each chose a human host of their own.",
      "",
      "Then they fought for a hundred years...",
      "and in the end, they all perished." },
    { "The legend says the primordial gods will return,",
      "choose human hosts once more,",
      "and the cycle will begin again." }
};

void show_lore() {
    for (const auto& page : LORE) {
        clear();
        attron(A_BOLD);
        center(2, "~ THE LEGEND ~");
        attroff(A_BOLD);

       
        int y = (LINES - 7) / 2;
        for (const string& line : page) {
            int x = (COLS - (int)line.size()) / 2;
            for (char c : line) {
                mvaddch(y, x++, c);
                refresh();
                napms(30);
            }
            y++;
        }

        center(LINES - 3, "[ ENTER : continue     S : skip ]");
        refresh();
        flushinp();  

        int ch;
        do {
            ch = getch();
        } while (!is_enter(ch) && ch != 's' && ch != 'S');

        if (!is_enter(ch)) return;  
    }
}


void show_ending() {
    clear();
    refresh();
    narrate("THE GENERAL FALLS", {
        "The general turns to ash and the fortress goes quiet.",
        "The people of Emberfall are safe... for now."
    });

    clear();
    center(LINES / 2 - 1, "TRIUNE");
    center(LINES / 2 + 1, "To be continued...");
    center(LINES / 2 + 3, "[ Press any key ]");
    refresh();
    getch();
    show_credits();
}


void show_game_over() {
    clear();
    refresh();
    narrate("GAME OVER", {
        "You fall to your knees and the fire in your hands goes out.",
        "",
        "But the legend says the cycle always begins again..."
    });

    clear();
    center(LINES / 2, "GAME OVER");
    center(LINES / 2 + 2, "[ Press any key ]");
    refresh();
    getch();
}


void ask_name(Player& player) {
    clear();
    center(10, "What is your name, hero?");
    move(12, (COLS - 16) / 2);              
    curs_set(1);                            
    echo();                                 

    char input[16];
    getnstr(input, 15);                     

    noecho();                               
    curs_set(0);

    if (input[0] != '\0') player.name = input;   

    int y, x;
    getyx(stdscr, y, x);                    
    center(y + 2, "Welcome, " + player.name + ".");
    refresh();
    napms(1500);
}

void show_credits() {
    clear();
    center(LINES / 2 - 3, "CREDITS");
    center(LINES / 2 - 1, "Made by:");
    center(LINES / 2, "NAME 1");
    center(LINES / 2 + 1, "NAME 2");
    center(LINES / 2 + 2, "NAME 3");
    center(LINES / 2 + 4, "[ Press any key ]");
    refresh();
    getch();
}
