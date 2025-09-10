#include <SFML/Graphics.hpp>
#include "Controller.hpp"

void Controller::init_window() {
    WIN.create(sf::VideoMode(CFG.WINW, CFG.WINH), CFG.TITLE);
}

void Controller::handle_events(sf::Event &ev) {
    // do something
}

void Controller::update() {

}

sf::RenderWindow* Controller::window() {
    return &WIN;
}
