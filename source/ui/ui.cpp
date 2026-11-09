#include <string>
#include <array>
#include <map>

#include <curses.h>

#include "keypad.h"

using namespace std;

int main() {
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);

	addstr(aegypten_keypad);
	move(0, 0);
	refresh();

	bool quit { false };
	int y { 0 };
	int x { 0 };
	int c { 0 };
	int L { 0 };

	while (!quit) {
		c = getch();
		switch (c) {
			case KEY_RIGHT:
				if (x < 9)
					++x;
				else
					x = 0;
				break;
			case KEY_LEFT:
				if (x > 0)
					--x;
				else
					x = 9;
				break;
			case KEY_UP:
				if (y > 0)
					--y;
				else
					y = 3;
				break;
			case KEY_DOWN:
				if (y < 3)
					++y;
				else
					y = 0;
				break;

			case ' ':
				move(5, 5 + L);
				addLetter(y, x, L);
				move(y, x);
				refresh();
				break;

			case 'q':
				quit = true;
				break;
		}

		move(y, aegypten_steps.at(x) + (y == 3 && x == 8 ? 3 : 0));
		refresh();
	}

	endwin();
	return EXIT_SUCCESS;
}
