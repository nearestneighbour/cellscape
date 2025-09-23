#include <cstdlib>

#include <SFML/Graphics.hpp>

#include "Grid.hpp"
#include "Pos.hpp"

Grid::Grid(const Config& cfg, sf::RenderWindow& win) :  CFG(cfg), G(CFG.GRID),
                                                        W(CFG.WINW/G), H(CFG.WINH/G),
                                                        WIN(win), R(sf::Vector2f(G, G)) {
    for (const Config::Source& s : cfg.SRC) {
        GRID.emplace(s.p, Cell(true, s.p, s.h, s.a));
    }
    std::srand(1);
}

void Grid::update() {
    for (Grid::iterator it = GRID.begin(); it != GRID.end();) {
        auto& [p, c] = *it;

        if (c.act(CFG.NORM)) {
            Pos tgt = p + Pos::DIR[std::rand() % 4];
            Grid::iterator itt = GRID.find(tgt);
            while ((!tgt.inside(W, H)) || (itt != GRID.end() && itt->second.is_source())) {
                tgt = p + Pos::DIR[std::rand() % 4];
                itt = GRID.find(tgt);
            }

            if (itt != GRID.end()) {
                Cell& peer = itt->second;
                c.engage(peer, CFG.MAXDIFF);
            } else {
                Cell newcell(false, tgt, c.get_hue(), 0);
                if (c.engage(newcell, CFG.MAXDIFF, CFG.HUESHIFT))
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

bool Grid::add_src(int x, int y, int h, unsigned char a) {
    if (h < 0) h = std::rand();
    Pos p(x / CFG.GRID, y / CFG.GRID);
    return (GRID.emplace(p, Cell(true, p, h, a)).second);
}
