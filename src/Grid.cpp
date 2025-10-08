#include <cstdlib>
#include <iostream>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"
#include "Grid.hpp"
#include "Pos.hpp"

Grid::Grid(const Config& cfg, sf::RenderWindow& win) :  CFG(cfg), G(CFG.GRID),
                                                        W(CFG.WINW/G), H(CFG.WINH/G),
                                                        WIN(win), R(sf::Vector2f(G, G)) {
    for (const Cell& c : cfg.CELLS) {
        GRID.emplace(c.get_pos(), c);
    }
    for (int i = 0; i < CFG.RANDFOOD; i++) {
        Pos p;
        do {
            p = random();
        } while (GRID.find(p) != GRID.end());
        GRID.emplace(p, Cell(false, true, p, 0, std::rand()));
    }
    for (int i = 0; i < CFG.RANDSRC; i++) {
        Pos p;
        do {
            p = random();
        } while (GRID.find(p) != GRID.end());
        GRID.emplace(p, Cell(true, false, p, std::rand(), 128 + (std::rand() % 128)));
    }
}

void Grid::update() {
    cycle++;
    for (iterator it = GRID.begin(); it != GRID.end();) {
        auto& [p, c] = *it;

        if (c.act(CFG.PROB, cycle)) {
            Pos tgt;
            iterator itt;
            bool found = false;
            int d = std::rand() % 4;
            for (int i = 0; i < 4; i++) {
                tgt = p + Pos::DIR[(d + i) % 4];
                itt = GRID.find(tgt);
                if (tgt.inside(W, H)) {
                    if (itt != GRID.end() && itt->second.is_source())
                        continue;
                    found = true;
                }
            }
            if (!found) continue;

            /*while ((!tgt.inside(W, H)) || (itt != GRID.end() && itt->second.is_source())) {
                tgt = p + Pos::DIR[std::rand() % 4];
                itt = GRID.find(tgt);
            }*/

            if (itt != GRID.end()) {
                Cell& peer = itt->second;
                c.engage(peer, CFG.MAXDIFF, CFG.HUESHIFT);
            } else {
                Cell newcell(false, false, tgt, c.get_hue(), 0);
                if (c.engage(newcell, CFG.MAXDIFF, CFG.HUESHIFT, true))
                    GRID.emplace(tgt, newcell);
            }
        }

        if (c.fade(CFG.FADE))
            it = GRID.erase(it);
        else
            it++;
    }
}

void Grid::draw() {
    for (auto& [p, c] : GRID) {
        R.setPosition(p * G);
        R.setFillColor(c.rgba());
        WIN.draw(R);
    }
}

bool Grid::add(bool s, bool f, const Pos& p, int h, unsigned char a) {
    if (h < 0) h = std::rand();
    return (GRID.emplace(p, Cell(s, f, p, h, a)).second);
}

bool Grid::add(bool s, bool f, int x, int y, int h, unsigned char a) {
    return add(s, f, Pos(x / CFG.GRID, y / CFG.GRID), h, a);
}

const Cell* Grid::get(Pos p) const {
    const_iterator it = GRID.find(p);
    if (it == GRID.end())
        return NULL;
    return &(it->second);
}

Pos Grid::random() const {
    return Pos(std::rand() % W, std::rand() % H);
}
