#include <SFML/Graphics.hpp>

#include "Controller.hpp"

Controller::Controller() : Controller(Config()) {}

Controller::Controller(std::string fname) : Controller(Config(fname)) {}

Controller::Controller(Config cfg) : CFG(cfg), GRID(CFG, WIN) {
    CFG.print();
    init_window();
}

void Controller::init_window() {
    WIN.create(sf::VideoMode(CFG.WINW, CFG.WINH), CFG.TITLE);
    WIN.setFramerateLimit(CFG.FPS);
}

void Controller::handle_events(sf::Event &ev) {
    // do something
}

void Controller::update() {
    GRID.update();
    GRID.draw();
}

sf::RenderWindow* Controller::window() {
    return &WIN;
}
