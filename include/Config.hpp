#ifndef CS_CFG_HPP
#define CS_CFG_HPP

#include <list>
#include <string>
#include <sstream>

#include "Pos.hpp"

struct Config {
    int WINW = 800, WINH = 800, GRID = 40, FPS = 30;
    std::string TITLE = "CELLSCAPE";

    int NORM = 10, HUESHIFT = 6, MAXDIFF = 30;
    float FADE = 0.1;

    struct Source {
        static const unsigned char COMMAS;
        Pos p;
        int h;
        unsigned char a;
    };
    std::list<Source> SRC{ { Pos(10, 10), 0, 255 } };

    Config();
    Config(std::string);
    void load(std::string);
    void error(std::ostringstream&) const;
    void print() const;
};

#endif
