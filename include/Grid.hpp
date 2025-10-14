#ifndef CS_GRID_HPP
#define CS_GRID_HPP

#include <unordered_map>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"
#include "Config.hpp"
#include "Pos.hpp"

class Grid {
    const Config& CFG;
    const unsigned int G, W, H;
    sf::RenderWindow& WIN;
    sf::RectangleShape R;
    std::unordered_map<Pos, Cell, Pos::Hash> GRID;
    unsigned char cycle = 0;

    typedef std::unordered_map<Pos, Cell, Pos::Hash>::iterator iterator;
    typedef std::unordered_map<Pos, Cell, Pos::Hash>::const_iterator const_iterator;

public:
    Grid(const Config&, sf::RenderWindow&);

    void update();
    void draw();
    bool add(bool, bool, const Pos&, int = -1, unsigned char = 255);
    bool add(bool, bool, int, int, int = -1, unsigned char = 255);

    const Cell* get(Pos) const;
    Pos random(bool = false) const;
    int size() const;

};

#endif
