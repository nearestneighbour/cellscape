#ifndef CS_CELL_HPP
#define CS_CELL_HPP

#include "Pos.hpp"

struct Cell {
    const bool src = false;
    const Pos p;

    short int hue;
    unsigned char alpha;

    Cell(bool, const Pos&, short int, unsigned char);
    
    sf::Color rgba() const;
    int shift(int) const;
    int diff(Cell&) const;
};

#endif
