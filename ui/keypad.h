#ifndef KEYPAD_H
#define KEYPAD_H

#include <ncurses.h>
#include <string>
#include <array>
#include <map>

using namespace std;

void addLetter(int y, int x, int &L);

static char *aegypten_keypad { \
R"(7 8 9 DEL AC ^2  sqrt sin asin x
4 5 6 *   /  exp ln   cos acos e
1 2 3 +   -  ^   nrt  tan atan p
0 . , E   =  ^-1 !    (      ) %

  f1=
  f2=
  f3=
  f4=
  f5=
  f6=)" \
};

static array<int, 10> aegypten_steps {0, 2, 4, 6, 10, 13, 17, 22, 26, 31};

typedef struct {
	int len;
	char *vorstellung;
} LetterInfo;

static map<pair<int, int>, LetterInfo> Letters {
	{pair(0, 0), LetterInfo{1, "7"}},
	{pair(0, 1), LetterInfo{1, "8"}},
	{pair(0, 2), LetterInfo{1, "9"}},
	{pair(0, 3), LetterInfo{-1, "\b \b\b"}},
	{pair(0, 4), LetterInfo{0, ""}}, // AC is special
	{pair(0, 5), LetterInfo{2, "^2"}},
	{pair(0, 6), LetterInfo{5, "sqrt("}},
	{pair(0, 7), LetterInfo{4, "sin("}},
	{pair(0, 8), LetterInfo{5, "asin("}},
	{pair(0, 9), LetterInfo{1, "x"}},

	{pair(1, 0), LetterInfo{1, "4"}},
	{pair(1, 1), LetterInfo{1, "5"}},
	{pair(1, 2), LetterInfo{1, "6"}},
	{pair(1, 3), LetterInfo{1, "*"}},
	{pair(1, 4), LetterInfo{1, "/"}},
	{pair(1, 5), LetterInfo{4, "exp("}},
	{pair(1, 6), LetterInfo{3, "ln("}},
	{pair(1, 7), LetterInfo{4, "cos("}},
	{pair(1, 8), LetterInfo{5, "acos("}},
	{pair(1, 9), LetterInfo{1, "e"}},

	{pair(2, 0), LetterInfo{1, "1"}},
	{pair(2, 1), LetterInfo{1, "2"}},
	{pair(2, 2), LetterInfo{1, "3"}},
	{pair(2, 3), LetterInfo{1, "+"}},
	{pair(2, 4), LetterInfo{1, "-"}},
	{pair(2, 5), LetterInfo{1, "^"}},
	{pair(2, 6), LetterInfo{4, "nrt("}},
	{pair(2, 7), LetterInfo{4, "tan("}},
	{pair(2, 8), LetterInfo{5, "atan("}},
	{pair(2, 9), LetterInfo{1, "p"}},

	{pair(3, 0), LetterInfo{1, "0"}},
	{pair(3, 1), LetterInfo{1, "."}},
	{pair(3, 2), LetterInfo{1, ","}},
	{pair(3, 3), LetterInfo{1, "E"}},
	{pair(3, 4), LetterInfo{1, "="}},
	{pair(3, 5), LetterInfo{3, "^-1"}},
	{pair(3, 6), LetterInfo{1, "!"}},
	{pair(3, 7), LetterInfo{1, "("}},
	{pair(3, 8), LetterInfo{1, ")"}},
	{pair(3, 9), LetterInfo{1, "p"}},
};

#endif
