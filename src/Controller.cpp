#include <cstdlib>
#include <ctime>

#include <SFML/Graphics.hpp>

#include "Controller.hpp"

Controller::Controller() : Controller(Config()) {}

Controller::Controller(std::string fname) : Controller(Config(fname)) {}

Controller::Controller(Config cfg) : CFG(cfg), GRID(CFG, WIN) {
    CFG.print();
    init_window();
    if (CFG.SEED > 0)
        std::srand(CFG.SEED);
    else
        std::srand(std::time(0));
}

void Controller::init_window() {
    WIN.create(sf::VideoMode(CFG.WINW, CFG.WINH), CFG.TITLE);
    WIN.setFramerateLimit(CFG.FPS);
}

void Controller::handle_events(sf::Event &ev) {
    if (ev.type == sf::Event::MouseButtonPressed) {
        if (ev.mouseButton.button == sf::Mouse::Left) {
            GRID.add(true, false, ev.mouseButton.x, ev.mouseButton.y);
        } else if (ev.mouseButton.button == sf::Mouse::Right) {
            GRID.add(false, true, ev.mouseButton.x, ev.mouseButton.y, 0, 128);
        }
    } else if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Space) {
        paused = (!paused);
    }
}

void Controller::update(bool clear, bool disp) {
    if (paused) return;

    if (clear) WIN.clear(sf::Color::Black);
    GRID.update();
    GRID.draw();
    if (disp) WIN.display();
}

sf::RenderWindow* Controller::window() {
    return &WIN;
}
