#ifndef CS_CFG_HPP
#define CS_CFG_HPP

#include <list>
#include <string>
#include <sstream>

#include "Pos.hpp"

struct Config {
    int WINW = 800, WINH = 800, GRID = 40, FPS = 30;

    std::string TITLE = "CELLSCAPE";

    std::list<Pos> SRC{Pos(1, 1)};

    Config();
    Config(std::string);
    void load(std::string);
    void error(std::ostringstream&) const;
    void print() const;
};

#endif
