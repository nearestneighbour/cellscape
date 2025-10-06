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

    sf::Text TXT;
    sf::Clock CLK;

    Grid GRID;

    bool paused = false;

public:
    Controller();
    Controller(std::string);
    Controller(Config);

    void handle_events(sf::Event&);
    void update(bool = true, bool = true);

    sf::RenderWindow* window();
};

#endif
