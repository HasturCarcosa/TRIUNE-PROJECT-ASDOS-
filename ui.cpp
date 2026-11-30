#include "ui.h"
using namespace std;

void center(int y, const string& text) {
    mvprintw(y, (COLS - (int)text.size()) / 2, "%s", text.c_str());
}

bool is_enter(int ch) {
    return ch == 10 || ch == 13 || ch == KEY_ENTER;
}

int choose(const vector<string>& options, int row) {
    int selected = 0;                       

    while (true) {
        
        for (int i = 0; i < (int)options.size(); i++) {
            move(row + i, 0);
            clrtoeol();                     
            if (i == selected) attron(A_REVERSE);
            mvprintw(row + i, 2, " %s ", options[i].c_str());
            if (i == selected) attroff(A_REVERSE);
        }
        refresh();

        
        int ch = getch();
        if (ch == KEY_UP && selected > 0) {
            selected--;
        } else if (ch == KEY_DOWN && selected < (int)options.size() - 1) {
            selected++;
        } else if (is_enter(ch)) {
            return selected;
        }
    }
}

void draw_hp(int row, const string& name, int hp, int max_hp) {
    if (hp < 0) hp = 0;
    int filled = hp * 10 / max_hp;          

    move(row, 2);
    clrtoeol();                             
    printw("%s [", name.c_str());
    for (int i = 0; i < 10; i++) {
        if (i < filled) {
            attron(COLOR_PAIR(1));          
            printw("#");
            attroff(COLOR_PAIR(1));
        } else {
            printw("-");
        }
    }
    printw("] %d/%d", hp, max_hp);
}

void narrate(const string& title, const vector<string>& lines) {
    int h = (int)lines.size() + 4;          
    int w = 70;                             
    int y = (25 - h) / 2;                   
    int x = (COLS - w) / 2;

    
    WINDOW* frame = newwin(h, w, y, x);
    keypad(frame, TRUE);
    box(frame, 0, 0);
    mvwprintw(frame, 0, 2, " %s ", title.c_str());
    mvwprintw(frame, h - 1, w - 22, " [ ENTER : continue ] ");
    wrefresh(frame);

    
    WINDOW* text = subwin(frame, h - 4, w - 4, y + 2, x + 2);

    int row = 0;
    for (const string& line : lines) {
        int col = 0;
        for (char c : line) {
            mvwaddch(text, row, col++, c);
            wrefresh(text);
            napms(15);
        }
        row++;
    }

   
    flushinp();                             
    int ch;
    do {
        ch = wgetch(frame);
    } while (!is_enter(ch));


    delwin(text);
    delwin(frame);
    touchwin(stdscr);
    refresh();
}
