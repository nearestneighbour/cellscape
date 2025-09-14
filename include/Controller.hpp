#ifndef CS_CTRL_HPP
#define CS_CTRL_HPP

#include <string>

#include <SFML/Graphics.hpp>

#include "Config.hpp"
#include "Grid.hpp"

class Controller {
    Config CFG;
    sf::RenderWindow WIN;
    void init_window();

    Grid GRID;

public:
    Controller();
    Controller(std::string);
    Controller(Config);

    void handle_events(sf::Event&);
    void update();

    sf::RenderWindow* window();
};

#endif
