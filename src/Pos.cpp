#include <functional>

#include <SFML/Graphics.hpp>

#include "Pos.hpp"

Pos::Pos() {}

Pos::Pos(int x, int y): x(x), y(y) {}

/*template <class T>
Pos::Pos(sf::Vector2<T> v) : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}

template <class T>
Pos::operator sf::Vector2<T>() const {
    return sf::Vector2<T>(static_cast<T>(x), static_cast<T>(y));
}*/

bool Pos::operator==(const Pos& p) const {
    return (p.x == x && p.y == y);
}

Pos Pos::operator+(const Pos& p) const {
    return Pos(x + p.x, y + p.y);
}

Pos Pos::operator-(const Pos& p) const {
    return Pos(x - p.x, y - p.y);
}

Pos Pos::operator*(float f) const {
    return Pos(x * f, y * f);
}

Pos Pos::operator/(float f) const {
    return Pos(x / f, y / f);
}

bool Pos::inside(int w, int h) const {
    return (x >= 0 && y >= 0 && x < w && y < h);
}

const Pos Pos::DIR[4] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

std::size_t Pos::Hash::operator()(const Pos& p) const {
    return std::hash<int>{}(p.x) ^ std::hash<int>{}(p.y);
}
