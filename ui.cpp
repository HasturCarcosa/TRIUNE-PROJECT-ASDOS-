#include "ui.h"
using namespace std;

void center(int y, const string& text) {
    mvprintw(y, (COLS - (int)text.size()) / 2, "%s", text.c_str());
}

bool is_enter(int ch) {
    return ch == 10 || ch == 13 || ch == KEY_ENTER;
}

int choose(const vector<string>& options, int row) {
    int selected = 0;                       // which option is highlighted

    while (true) {
        // draw every option, the selected one in reverse colors
        for (int i = 0; i < (int)options.size(); i++) {
            move(row + i, 0);
            clrtoeol();                     // erase the old text on this row
            if (i == selected) attron(A_REVERSE);
            mvprintw(row + i, 2, " %s ", options[i].c_str());
            if (i == selected) attroff(A_REVERSE);
        }
        refresh();

        // read a key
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
    int filled = hp * 10 / max_hp;          // how many '#' out of 10

    move(row, 2);
    clrtoeol();                             // erase the old bar first
    printw("%s [", name.c_str());
    for (int i = 0; i < 10; i++) {
        if (i < filled) {
            attron(COLOR_PAIR(1));          // red bar
            printw("#");
            attroff(COLOR_PAIR(1));
        } else {
            printw("-");
        }
    }
    printw("] %d/%d", hp, max_hp);
}

void narrate(const string& title, const vector<string>& lines) {
    int h = (int)lines.size() + 4;          // height: the lines + border + spaces
    int w = 70;                             // width
    int y = (25 - h) / 2;                   // put the box in the middle of the map
    int x = (COLS - w) / 2;

    // 1. the frame
    WINDOW* frame = newwin(h, w, y, x);
    keypad(frame, TRUE);
    box(frame, 0, 0);
    mvwprintw(frame, 0, 2, " %s ", title.c_str());
    mvwprintw(frame, h - 1, w - 22, " [ ENTER : continue ] ");
    wrefresh(frame);

    // 2. the text area inside the frame
    //    (subwin uses SCREEN positions, so we add y and x of the frame)
    WINDOW* text = subwin(frame, h - 4, w - 4, y + 2, x + 2);

    // 3. type the lines, one letter at a time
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

    // 4. wait for ENTER
    flushinp();                             // ignore keys pressed while typing
    int ch;
    do {
        ch = wgetch(frame);
    } while (!is_enter(ch));

    // 5. close the box and redraw the screen behind it
    delwin(text);
    delwin(frame);
    touchwin(stdscr);
    refresh();
}

void draw_line(int row) {
    for (int i = 0; i < COLS; i++) {
        mvaddch(row, i, '-');
    }
}
