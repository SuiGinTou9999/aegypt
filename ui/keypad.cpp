#include "keypad.h"

using namespace std;

void addLetter(int y, int x, int &len) {
	// the only letters allowed when len is too long are DEL and AC
	if ((pair(y, x) != pair(0, 3) && pair(y, x) != pair(0, 4)) && len > 40)
		return;
	// also if the field is empty you can't DEL
	if (pair(y, x) == pair(0, 3) && len == 0)
		return;

	// AC
	if (pair(y, x) == pair(0, 4)) {
		move(5, 5);
		for (int i = 0; i < len; ++i)
			addch(' ');
		move(5, 5);
		len = 0;
	}

	addstr(Letters[pair(y, x)].vorstellung);
	len += Letters[pair(y, x)].len;
}
