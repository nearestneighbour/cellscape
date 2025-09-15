#ifndef CS_CFG_HPP
#define CS_CFG_HPP

#include <unordered_map>
#include <string>
#include <sstream>

#include "Pos.hpp"

struct Config {
    int WINW = 800, WINH = 800, GRID = 40, FPS = 30;
    std::string TITLE = "CELLSCAPE";

    int DIVIDE = 2, HUEDIFF = 6, MAXDIFF = 30;

    std::unordered_map<Pos, int, Pos::Hash> SRC{{Pos(1, 1), 0}};

    Config();
    Config(std::string);
    void load(std::string);
    void error(std::ostringstream&) const;
    void print() const;
};

#endif
