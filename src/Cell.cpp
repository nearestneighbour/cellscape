#include <cstdlib>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"

Cell::Cell(bool s, const Pos& p, short int h, unsigned char a)
: src(s), p(p), hue(h), alpha(a) {
    hue = hue % 360;
    while (hue < 0) hue += 360;
}

sf::Color Cell::rgba() const {
    int reg = hue / 60;
    int rem = (hue % 60) * 255 / 60;

    int r = 0, g = 0, b = 0;

    switch (reg) {
        case 0: r = 255; g = rem; break;
        case 1: r = 255 - rem; g = 255; break;
        case 2: g = 255; b = rem; break;
        case 3: g = 255 - rem; b = 255; break;
        case 4: r = rem; b = 255; break;
        case 5: r = 255; b = 255 - rem; break;
    }

    return sf::Color(r, g, b, alpha);
}

int Cell::shift(int delta) const { // TODO: normal distribution
    if (std::rand() % 2)
        return hue + delta;
    return hue - delta;
}

int Cell::diff(Cell& c) const {
    int h = (hue - c.hue) % 360;
    while (h < 0) h += 360;
    return h;
}
