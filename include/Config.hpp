#ifndef CS_CFG_HPP
#define CS_CFG_HPP

#include <list>
#include <string>
#include <sstream>

#include "Cell.hpp"

struct Config {
    int WINW = 800, WINH = 800, GRID = 40, FPS = 30;
    std::string TITLE = "CELLSCAPE";

    float PROB = 0.1;
    int HUESHIFT = 6, MAXDIFF = 30;
    float FADE = 0.1;

    std::list<Cell> CELLS{
        { true, false, 10, 10, 0, 255 },
        { false, true, 13, 13, 0, 200 },
    };

    Config();
    Config(std::string);
    void load(std::string);
    void error(std::ostringstream&) const;
    void print() const;
};

#endif
