#ifndef CS_GRID_HPP
#define CS_GRID_HPP

#include <unordered_map>

#include <SFML/Graphics.hpp>

#include "Config.hpp"
#include "Pos.hpp"

class Grid {
    struct Cell {
        Pos p;
        int hue;
        unsigned char alpha;
        bool src = false;
        sf::Color rgba();
    };

    const int G, W, H;
    std::unordered_map<Pos, Cell, Pos::Hash> GRID;

    sf::RenderWindow& WIN;
    sf::RectangleShape R;

public:
    Grid(const Config&, sf::RenderWindow&);

    void update();
    void draw();
};

#endif
