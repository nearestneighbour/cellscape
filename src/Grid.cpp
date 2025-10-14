#include <cstdlib>
#include <iostream>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"
#include "Grid.hpp"
#include "Pos.hpp"

Grid::Grid(const Config& cfg, sf::RenderWindow& win) :  CFG(cfg), G(CFG.GRID),
                                                        W(CFG.WINW/G), H(CFG.WINH/G),
                                                        WIN(win), R(sf::Vector2f(G, G)) {
    Cell::CFG = &cfg;

    for (int i = 0; i < CFG.RANDFOOD; i++) {
        if (Pos p = random(true); p.valid())
            GRID.emplace(p, Cell(false, true, p, 0, std::rand()));
    }
    for (int i = 0; i < CFG.RANDSRC; i++) {
        if (Pos p = random(true); p.valid())
            GRID.emplace(p, Cell(true, false, p, std::rand(), 128 + (std::rand() % 128)));
    }
    for (const Cell& c : cfg.CELLS) {
        GRID.emplace(c.get_pos(), c);
    }
}

void Grid::update() {
    cycle++;
    for (iterator it = GRID.begin(); it != GRID.end();) {
        auto& [p, c] = *it;

        if (c.act(cycle)) {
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

            if (itt != GRID.end()) {
                Cell& peer = itt->second;
                c.engage(peer);
            } else {
                Cell newcell(false, false, tgt, c.get_hue(), 0);
                if (c.engage(newcell, true))
                    GRID.emplace(tgt, newcell);
            }
        }

        if (c.fade())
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

Pos Grid::random(bool empty) const {
    if (!empty)
        return Pos(std::rand() % W, std::rand() % H);
    if (GRID.size() == (W * H / (G * G)))
        return Pos(-1, -1);

    Pos p;
    do {
        p.x = std::rand() % W;
        p.y = std::rand() % H;
    } while (GRID.find(p) != GRID.end());

    return p;
}

int Grid::size() const {
    return GRID.size();
}
