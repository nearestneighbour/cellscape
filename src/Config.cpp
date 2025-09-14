#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

#include "Config.hpp"
#include "Pos.hpp"

Config::Config() {}

Config::Config(std::string fname) {
    load(fname);
}

void Config::load(std::string fname) {
    if (fname == "") return;
    SRC.clear();

    std::ifstream f(fname);
    if (!f) {
        f.open("config/" + fname);
        if (!f)
            { std::cerr << "Could not load config file " << fname << std::endl; exit(0); }
    }

    const std::unordered_map<std::string, void(*)(const std::string&, Config*)> ConfMap {
        { "WINW",  [](const std::string& s, Config* c) { c->WINW  = std::stoi(s); } },
        { "WINH",  [](const std::string& s, Config* c) { c->WINH  = std::stoi(s); } },
        { "GRID",  [](const std::string& s, Config* c) { c->GRID  = std::stoi(s); } },
        { "FPS",   [](const std::string& s, Config* c) { c->FPS   = std::stoi(s); } },
        { "TITLE", [](const std::string& s, Config* c) { c->TITLE = s;            } },
        { "SRC",   [](const std::string& s, Config* c) {
            std::size_t ix = s.find(',');
            if (ix == std::string::npos)
                { std::cerr << "Invalid config line: " << s << std::endl; exit(0); }
            int x = std::stoi(s.substr(0, ix)), y = std::stoi(s.substr(ix + 1));
            c->SRC.push_back(Pos(x, y));
        } },
    };

    std::string ln, key, val;
    while (std::getline(f, ln)) {
        if (ln.empty() || ln[0] == '#') continue;
        ln.erase(std::remove(ln.begin(), ln.end(), ' '), ln.end());

        std::size_t ix = ln.find('=');
        if (ix == std::string::npos)
            { std::cerr << "Invalid config line: " << ln << std::endl; exit(0); }

        key = ln.substr(0, ix);
        val = ln.substr(ix + 1);

        if (auto i = ConfMap.find(key); i != ConfMap.end())
            { i->second(val, this); }
        else
            { std::cerr << "Unknown setting: " << key << std::endl; exit(0); }
    }
}

void Config::error(std::ostringstream& oss) const {
    std::cerr << oss.str() << std::endl;
    exit(0);
}

void Config::print() const {
    std::cout << "FPS: " << FPS << "\nWIN: " << WINW << ", " << WINH;
    std::cout << "\nGRID: "<< GRID << "\nSOURCES:\n";
    for (const Pos& s : SRC) {
        std::cout << s.x << "," << s.y << std::endl;
    }
}
