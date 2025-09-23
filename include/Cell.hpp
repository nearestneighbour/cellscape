#ifndef CS_CELL_HPP
#define CS_CELL_HPP

#include "Pos.hpp"

class Cell {
    const bool src = false;
    const Pos p;

    short int hue;
    unsigned char alpha;

public:
    Cell(bool, const Pos&, short int, unsigned char);

    bool is_source();
    int get_alpha();
    int get_hue();

    bool act(int);
    bool engage(Cell&, int, int = -1);
    bool fade(int);

    sf::Color rgba() const;
    int shift(int) const;
    int diff(Cell&) const;

    static int normalize(int);
};

#endif
