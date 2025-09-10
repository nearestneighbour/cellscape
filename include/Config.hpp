#include <string>
#include <sstream>

struct Config {
    int WINW = 800, WINH = 800, GRID = 40, FPS = 60;
    std::string TITLE = "CULTURE";

    Config();
    Config(std::string);
    void load(std::string);
    void error(std::ostringstream&);
};
