CC = g++
OPTS = -std=c++23 -Wno-write-strings
LDFLAGS = -lncurses

ui: ui.o keypad.o
	$(CC) $(OPTS) $(LDFLAGS) ui.o keypad.o -o ui
ui.o: ui.cpp
	$(CC) $(OPTS) $(LDFLAGS) -c ui.cpp
keypad.o: keypad.cpp keypad.h
	$(CC) $(OPTS) $(LDFLAGS) -c keypad.cpp
