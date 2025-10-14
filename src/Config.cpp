#include <algorithm>
#include <ctime>
#include <fstream>
#include <iostream>
#include <list>
#include <sstream>

#include "Config.hpp"
#include "Pos.hpp"

Config::Config() {}

Config::Config(std::string fname) {
    load(fname);
}

void Config::load(std::string fname) {
    if (fname == "") return;
    CELLS.clear();

    std::ifstream f(fname);
    if (!f) {
        f.open("config/" + fname);
        if (!f)
            error("Could not load config file ", fname);
    }

    const std::unordered_map<std::string, void(*)(const std::string&, Config*)> ConfMap {
        { "WINW",      [](const std::string& s, Config* c) { c->WINW      = std::stoi(s); } },
        { "WINH",      [](const std::string& s, Config* c) { c->WINH      = std::stoi(s); } },
        { "GRID",      [](const std::string& s, Config* c) { c->GRID      = std::stoi(s); } },
        { "FPS",       [](const std::string& s, Config* c) { c->FPS       = std::stoi(s); } },
        { "TITLE",     [](const std::string& s, Config* c) { c->TITLE     = s;            } },
        { "FONTNAME",  [](const std::string& s, Config* c) { c->FONTNAME  = s;            } },
        { "SHOWFPS",   [](const std::string& s, Config* c) { c->SHOWFPS   = s == "1";     } },
        { "SHOWCELL",  [](const std::string& s, Config* c) { c->SHOWCELL  = s == "1";     } },
        { "PRINTCFG",  [](const std::string& s, Config* c) { c->PRINTCFG  = s == "1";     } },
        { "SEED",      [](const std::string& s, Config* c) { c->SEED      = std::stoi(s); } },
        { "PROB",      [](const std::string& s, Config* c) { c->PROB      = std::stof(s); } },
        { "HUESHIFT",  [](const std::string& s, Config* c) { c->HUESHIFT  = std::stoi(s); } },
        { "MAXDIFF",   [](const std::string& s, Config* c) { c->MAXDIFF   = std::stoi(s); } },
        { "FADE",      [](const std::string& s, Config* c) { c->FADE      = std::stof(s); } },
        { "TAKEALL",   [](const std::string& s, Config* c) { c->TAKEALL   = s == "1";     } },
        { "CLICKADD",  [](const std::string& s, Config* c) { c->CLICKADD  = s == "1";     } },
        { "RANDFOOD",  [](const std::string& s, Config* c) { c->RANDFOOD  = std::stoi(s); } },
        { "RANDSRC",   [](const std::string& s, Config* c) { c->RANDSRC   = std::stoi(s); } },
        { "GENFOOD",   [](const std::string& s, Config* c) { c->GENFOOD   = std::stof(s); } },
        { "CELL",      [](const std::string& s, Config* c) {
            std::size_t ix1 = s.find(','), ix2 = s.find(',', ix1+1), ix3 = s.find(',', ix2+1);
            std::size_t ix4 = s.find(',', ix3+1), ix5 = s.find(',', ix4+1);
            if (ix1 == std::string::npos || ix2 == std::string::npos || ix3 == std::string::npos)
                error("Invalid config line: ", s);

            c->CELLS.push_back(Cell(
                (s.substr(0, ix1) == "1"),
                (s.substr(ix1+1, ix2) == "1"),
                std::stoi(s.substr(ix2+1, ix3)),
                std::stoi(s.substr(ix3+1, ix4)),
                std::stoi(s.substr(ix4+1, ix5)),
                static_cast<unsigned char>(std::stoi(s.substr(ix5+1)))
            ));
        } },
    };

    std::string ln, key, val;
    while (std::getline(f, ln)) {
        if (ln.empty() || ln[0] == '#') continue;
        ln.erase(std::remove(ln.begin(), ln.end(), ' '), ln.end());

        std::size_t ix = ln.find('=');
        if (ix == std::string::npos)
            error("Invalid config line: ", ln);

        key = ln.substr(0, ix);
        val = ln.substr(ix + 1);

        if (auto i = ConfMap.find(key); i != ConfMap.end())
            i->second(val, this);
        else
            error("Unknown setting: ", key);
    }

    if (!FONT.loadFromFile(FONTNAME))
        error("Couldn't load font ", FONTNAME);

    int maxfree = WINW * WINH / (GRID * GRID) - CELLS.size();
    if (RANDFOOD + RANDSRC > maxfree)
        error("Too much food and/or sources: ", RANDFOOD + RANDSRC, "(max: ", maxfree, ")");

    if (SEED > 0)
        std::srand(SEED);
    else
        std::srand(std::time(0));
}

void Config::print() const {
    std::cout << "WIN:       " << WINW      << ", " << WINH << std::endl;
    std::cout << "GRID:      " << GRID      << std::endl;
    std::cout << "FPS:       " << FPS       << std::endl;
    std::cout << "TITLE:     " << TITLE     << std::endl;
    std::cout << "FONTNAME:  " << FONTNAME  << std::endl;
    std::cout << "SHOWFPS:   " << SHOWFPS   << std::endl;
    std::cout << "SHOWCELL:  " << SHOWCELL  << std::endl;
    std::cout << "PRINTCFG:  " << PRINTCFG  << std::endl;
    std::cout << "SEED:      " << SEED      << std::endl;
    std::cout << "PROB:      " << PROB      << std::endl;
    std::cout << "HUESHIFT:  " << HUESHIFT  << std::endl;
    std::cout << "MAXDIFF:   " << MAXDIFF   << std::endl;
    std::cout << "FADE:      " << FADE      << std::endl;
    std::cout << "TAKEALL:   " << TAKEALL   << std::endl;
    std::cout << "CLICKADD:  " << CLICKADD  << std::endl;
    std::cout << "RANDFOOD:  " << RANDFOOD  << std::endl;
    std::cout << "RANDSRC:   " << RANDSRC   << std::endl;
    std::cout << "GENFOOD:   " << GENFOOD   << std::endl;

    if (CELLS.size() > 0) {
        std::cout << "CELLS:\n";
        for (const Cell& c : CELLS)
            c.print();
    }
}

template<typename T, typename... R>
void Config::error(const T& err, const R&... err1) {
    std::cerr << err;
    ((std::cerr << err1), ...);
    std::cerr << std::endl;
    exit(0);
}
