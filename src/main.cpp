#include <string>
#include <SFML/Graphics.hpp>
#include "Controller.hpp"

sf::RenderWindow *W;
void handle_events(Controller&, sf::Event&);

int main(int argc, char** argv) {
    std::string fname = (argc > 1) ? argv[1] : "default.conf";
    Controller CTRL(fname);
    W = CTRL.window();

    while (W->isOpen()) {
        sf::Event ev;
        while (W->pollEvent(ev))
            handle_events(CTRL, ev);

        W->clear(sf::Color::Black);
        CTRL.update();
        W->display();
    }

    return 0;
}

void handle_events(Controller& c, sf::Event &ev) {
    if (ev.type == sf::Event::Closed) {
        W->close();
    } else if (ev.type == sf::Event::MouseButtonPressed) { // change to escape
        if (ev.mouseButton.button == sf::Mouse::Right) {
            W->close();
        }
    } else {
        c.handle_events(ev);
    }
}
