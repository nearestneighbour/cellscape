#include <cstdlib>
#include <sstream>

#include <SFML/Graphics.hpp>

#include "Cell.hpp"
#include "Controller.hpp"

Controller::Controller() : Controller(Config()) {}

Controller::Controller(std::string fname) : Controller(Config(fname)) {}

Controller::Controller(Config cfg) : CFG(cfg), TXT("", CFG.FONT), GRID(CFG, WIN) {
    if (CFG.PRINTCFG) CFG.print();
    init_window();

    //TXT.setCharacterSize();
    TXT.setPosition(5, 5);
    TXT.setOutlineThickness(2);
    TXT.setFont(CFG.FONT);
}

void Controller::init_window() {
    WIN.create(sf::VideoMode(CFG.WINW, CFG.WINH), CFG.TITLE);
    WIN.setFramerateLimit(CFG.FPS);
}

void Controller::handle_events(sf::Event &ev) {
    if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Space)
        paused = (!paused);
    if (paused) return;
    if (!CFG.CLICKADD) return;

    if (ev.type == sf::Event::MouseButtonPressed) {
        if (ev.mouseButton.button == sf::Mouse::Left) {
            GRID.add(true, false, ev.mouseButton.x, ev.mouseButton.y);
        } else if (ev.mouseButton.button == sf::Mouse::Right) {
            GRID.add(false, true, ev.mouseButton.x, ev.mouseButton.y, 0, 128);
        }
    }
}

void Controller::update(bool clear, bool disp) {
    if (paused) return;

    if (CFG.GENFOOD > 0 && static_cast<double>(std::rand()) / RAND_MAX < CFG.GENFOOD) {
        if (Pos p = GRID.random(true); p.valid())
            GRID.add(false, true, p, 0, std::rand() % 256);
    }

    if (clear) WIN.clear(sf::Color::Black);
    GRID.update();
    GRID.draw();

    if (CFG.SHOWFPS || CFG.SHOWNUM || CFG.SHOWCELL) {
        std::ostringstream ss;

        if (CFG.SHOWFPS) {
            float time = CLK.restart().asSeconds();
            float fps = 1.f / time;
            ss << "FPS: " << fps << std::endl;
        }

        if (CFG.SHOWNUM) {
            ss << "CELLS: " << GRID.size() << std::endl;
        }

        if (CFG.SHOWCELL) {
            const Cell* it = GRID.get(sf::Mouse::getPosition(WIN) / CFG.GRID);
            if (it != NULL) {
                ss << "ALPHA: "  << it->get_alpha() << std::endl;
                ss << "HUE: "    << it->get_hue()   << std::endl;
                ss << "SOURCE: " << it->is_source() << std::endl;
                ss << "FOOD: "   << it->is_food()   << std::endl;
            }
        }

        TXT.setString(ss.str());
        WIN.draw(TXT);
    }

    if (disp) WIN.display();
}

sf::RenderWindow* Controller::window() {
    return &WIN;
}
