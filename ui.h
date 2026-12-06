#pragma once
#include <ncurses.h>
#include <string>
#include <vector>

// Prints text in the middle of row y.
void center(int y, const std::string& text);

// True if ch is the Enter key.
bool is_enter(int ch);

// Menu. The options appear from screen row "row".
// UP / DOWN move the highlight, ENTER chooses.
// Returns 0 for the first option, 1 for the second, and so on.
int choose(const std::vector<std::string>& options, int row);

// Draws one HP bar on a row, for example:  You [#######---] 70/100
void draw_hp(int row, const std::string& name, int hp, int max_hp);

// A box with typed text. It appears over the screen and closes after ENTER.
void narrate(const std::string& title, const std::vector<std::string>& lines);

// Draws a line of '-' across the whole row.
void draw_line(int row);
