#include <cstdlib>
#include <iostream>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"
#include "Config.hpp"

Cell::Cell(bool s, bool f, const Pos& p, int h, unsigned char a)
: src(s), food(f), p(p), hue(normalize(h)), alpha(a) {}

Cell::Cell(bool s, bool f, int x, int y, int h, unsigned char a)
: Cell(s, f, Pos(x, y), h, a) {}

bool Cell::is_source() const { return src; }
bool Cell::is_food()   const { return food; }
Pos  Cell::get_pos()   const { return p; }
int  Cell::get_alpha() const { return static_cast<int>(alpha); }
int  Cell::get_hue()   const { return hue; }

bool Cell::act(unsigned char c) {
    if (food) return false;
    if (cycle == c) return false;
    cycle = c;
    return CFG->PROB * alpha > std::rand() % 256;
}

bool Cell::engage(Cell& c, bool newcell) {
    if (cycle == c.cycle)
        return false;
    if (food)
        return false;

    if (newcell) {
        c.hue = shift(CFG->HUESHIFT);
        int diff = (alpha - c.alpha) / 2;
        if (!src) alpha -= diff;
        c.alpha = diff;
    } else if (c.food) {
        c.food = false;
        c.hue = hue;
    } else if (diff(c) > CFG->MAXDIFF) {
        if (alpha < c.alpha)
            return false;
        if (CFG->TAKEALL) {
            c.hue = hue;
        } else {
            alpha -= c.alpha;
            int diff = alpha / 2;
            if (!src) alpha -= diff;
            c.alpha = diff;
        }
    } else {
        if (!c.src) {
            int diff = (alpha - c.alpha) / 2;
            if (!src) alpha -= diff;
            c.alpha += diff;
        }
    }
    c.cycle = cycle;
    return true;
}

bool Cell::fade() {
    if (src) return false;
    alpha -= CFG->FADE;
    return (alpha <= 1);
}

sf::Color Cell::rgba() const {
    if (food) return sf::Color(alpha, alpha, alpha);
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

void Cell::print() const {
    std::cout << "  " << src << "," << food << "," << p.x << "," << p.y<< "," << hue << "," << (int)alpha << std::endl;
}

const Config* Cell::CFG;

int Cell::normalize(int h) {
    h = h % 360;
    while (h < 0) h += 360;
    return h;
}
