#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <sstream>
#include <string>
#include <cassert>

const int EMPTY = 0;
const int WALL = 2;
const int EXIT = 3;
const int APPLE = 4;

struct Point {
    int r, c;
    bool operator==(const Point& other) const { return r == other.r && c == other.c; }
    bool operator!=(const Point& other) const { return !(*this == other); }
};

static struct termios old_t, new_t;

const std::vector<int> greenscale{
    46, 47, 48, 49, 50, 51, 87, 123,
    159, 195, 231, 230, 229, 228, 227, 226};

void printRGB(int r, int g, int b, const std::string& txt) {
    std::cout << "\033[38;2;" << r << ";" << g << ";" << b << "m" << txt << "\033[0m";
}

void init_termios(int echo) {
    tcgetattr(0, &old_t);
    new_t = old_t;
    new_t.c_lflag &= ~ICANON;
    if (echo) new_t.c_lflag |= ECHO;
    else new_t.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &new_t);
}

void reset_termios() { tcsetattr(0, TCSANOW, &old_t); }

char getch_(int echo) {
    char ch;
    init_termios(echo);
    ch = getchar();
    reset_termios();
    return ch;
}
