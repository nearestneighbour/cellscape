#include <string>
#include <SFML/Graphics.hpp>
#include "Config.hpp"

class Controller {
    Config CFG;
    sf::RenderWindow WIN;
    void init_window();

    Grid GRID;

public:
    Controller()                               { init_window(); };
    Controller(std::string fname) : CFG(fname) { init_window(); };
    Controller(Config& cfg)       : CFG(cfg)   { init_window(); };

    void handle_events(sf::Event&);
    void update();

    sf::RenderWindow* window();
};
