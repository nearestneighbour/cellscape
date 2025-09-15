#include <cstdlib>

#include <SFML/Graphics.hpp>

#include "Grid.hpp"
#include "Pos.hpp"

Grid::Grid(const Config& cfg, sf::RenderWindow& win) :  CFG(cfg), G(CFG.GRID),
                                                        W(CFG.WINW/G), H(CFG.WINH/G),
                                                        WIN(win), R(sf::Vector2f(G, G)) {
    for (const auto& [p, h] : cfg.SRC) {
        GRID.emplace(p, Cell(true, p, h, 255));
    }
    std::srand(1);
}

void Grid::update() { // TODO: clean up code
    for (auto it = GRID.begin(); it != GRID.end();) {
        auto& [p, c] = *it;
        int prob = CFG.DIVIDE * (std::rand() % 256);

        if (c.alpha > prob) {
            Pos tgt = p + Pos::DIR[std::rand() % 4];
            while (!tgt.inside(W, H)) {
                tgt = p + Pos::DIR[std::rand() % 4];
            }

            iterator it = GRID.find(tgt);

            if (it == GRID.end() && c.alpha > 1) {
                 unsigned char alpha = c.alpha / 2;
                 int hue = c.shift(CFG.HUEDIFF);

                 c.alpha -= alpha;
                 GRID.emplace(tgt, Cell(false, tgt, hue, alpha));
            } else {
                Cell& peer = it->second;
                if (peer.src) continue; // TODO: bordering source makes it less likely to act?

                if (c.diff(peer) < CFG.MAXDIFF) { // TODO: make stochastic
                    c.alpha += (peer.alpha - c.alpha) / 2;
                    peer.alpha += (c.alpha - peer.alpha) / 2;
                } else {
                    if (c.alpha > peer.alpha) {
                        peer.hue = c.hue;
                    }
                }
            }
        }

        if (c.src) {
            c.alpha = 255;
        } else if (c.alpha <= 1) {
            it = GRID.erase(it); continue;
        } else {
            c.alpha--;
        }
        it++;
    }
}

void Grid::draw() {
    for (auto& [p, c] : GRID) {
        R.setPosition(c.p * G);
        R.setFillColor(c.rgba());
        WIN.draw(R);
    }
}
