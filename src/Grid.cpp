#include <cstdlib>

#include <SFML/Graphics.hpp>

#include "Grid.hpp"
#include "Pos.hpp"

#include <iostream>

Grid::Grid(const Config& cfg, sf::RenderWindow& win) :  G(cfg.GRID), W(cfg.WINW/G), H(cfg.WINH/G),
                                                        WIN(win), R(sf::Vector2f(G, G)) {
    for (const Pos& s : cfg.SRC) {
        GRID.emplace(s, Cell { .p = s, .hue = 0, .alpha = 255, .src = true });
    }
    std::srand(1);
}

void Grid::update() {
    for (auto it = GRID.begin(); it != GRID.end();) {
        auto& [p, c] = *it;
        int prob = 4 * (std::rand() % 256);

        if (c.alpha > prob) {
            Pos tgt = p + Pos::DIR[std::rand() % 4];
            while (!tgt.inside(W, H)) {
                tgt = p + Pos::DIR[std::rand() % 4];
            }

            std::unordered_map<Pos, Grid::Cell, Pos::Hash>::iterator it = GRID.find(tgt);
            // TODO: make this code cleaner
            if (it == GRID.end() && c.alpha > 1) {
                 unsigned char alpha = c.alpha / 2;
                 c.alpha -= alpha;
                 GRID.emplace(tgt, Cell { .p = tgt, .hue = c.hue, .alpha = alpha }); // TODO: shift hue
            } else {
                Cell& peer = it->second;
                if (peer.src) continue; // TODO: bordering source makes it less likely to act

                if (c.hue == peer.hue) { // TODO: stochastic based on hue difference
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

sf::Color Grid::Cell::rgba() {
    hue = hue % 360;
    if (hue < 0) hue += 360;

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
