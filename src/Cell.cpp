#include <cstdlib>
#include <iostream>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"

Cell::Cell(bool s, const Pos& p, short int h, unsigned char a)
: src(s), p(p), hue(normalize(h)), alpha(a) {

}

bool Cell::is_source()  { return src; }
int  Cell::get_alpha()  { return static_cast<int>(alpha); }
int  Cell::get_hue()    { return hue; }

bool Cell::act(int prob) {
    return alpha > prob * (std::rand() % 256);
}

bool Cell::engage(Cell& c, int maxdiff, int hueshift) {
    if (hueshift > 0) { // new cell
        c.hue = shift(hueshift);
        int diff = (alpha - c.alpha) / 2;
        if (!src) alpha -= diff;
        c.alpha = diff;
    } else if (diff(c) > maxdiff){ // TODO: make stochastic
        if (alpha < c.alpha) // TODO; cost function for attack (e.g. diminish both by 20%)
            return false;
        c.hue = hue;
    } else {
        int diff = (alpha - c.alpha) / 2;
        if (!src) alpha -= diff;
        if (!c.src) c.alpha += diff;
    }
    return true;
}

bool Cell::fade(int f) {
    if (src) return false;
    alpha -= f;
    return (alpha <= 1);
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
    int h;
    if (std::rand() % 2)
        h = hue + delta;
    else
        h = hue - delta;
    return normalize(h);
}

int Cell::diff(Cell& c) const {
    int h = (hue - c.hue) % 360;
    while (h < 0) h += 360;
    return h;
}

int Cell::normalize(int h) {
    h = h % 360;
    while (h < 0) h += 360;
    return h;
}
