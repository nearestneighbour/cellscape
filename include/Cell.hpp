#ifndef CS_CELL_HPP
#define CS_CELL_HPP

#include "Curve.hpp"
#include "Pos.hpp"

class Config;

class Cell {
    bool src, food;
    const Pos p;

    int hue;
    float alpha;
    unsigned char cycle = 0;

    static Curve CellCurve;

public:
    Cell(bool, bool, const Pos&, int, unsigned char);
    Cell(bool, bool, int, int, int, unsigned char);

    bool is_source() const;
    bool is_food() const;
    Pos get_pos() const;
    int get_alpha() const;
    int get_hue() const;

    bool act(unsigned char = 0);
    bool engage(Cell&, bool = false);
    bool fade();

    sf::Color rgba() const;
    int shift(int) const;
    int diff(Cell&) const;
    void print() const;

    static const Config* CFG;
    static int normalize(int);
};

#endif
