#include <ncurses.h>
#include <cstdio>
#include <string>
#include <vector>
using namespace std;

void center(int y, const string& text) {
    mvprintw(y, (COLS - (int)text.size()) / 2, "%s", text.c_str());
}

bool is_enter(int ch) {
    return ch == 10 || ch == 13 || ch == KEY_ENTER;
}

bool title_screen() {
    int selected = 0;

    while (true) {
        clear();
        center(3, "      (A)      ");
        center(4, "      / \\      ");
        center(5, "     /   \\     ");
        center(6, "    /     \\    ");
        center(7, "(M)---------(T)");

        attron(A_BOLD);
        center(10, "TRIUNE");
        attroff(A_BOLD);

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

void start_game() {
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (LINES < 24 || COLS < 64) {
        endwin();
        printf("Terminal too small. Please enlarge it to at least 64 x 24.\n");
        return 1;
    }

    if (title_screen()) {
        show_lore();
        start_game();
    }

    endwin();
    return 0;
}