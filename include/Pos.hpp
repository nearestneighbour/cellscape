#ifndef CS_POS_HPP
#define CS_POS_HPP

#include <functional>

#include <SFML/Graphics.hpp>

struct Pos {
    int x, y;

    Pos();
    Pos(int, int);

    template <class T>
    Pos(sf::Vector2<T> v) : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {};

    template <class T>
    operator sf::Vector2<T>() const {
        return sf::Vector2<T>(static_cast<T>(x), static_cast<T>(y));
    };

    bool operator==(const Pos&) const;
    Pos operator+(const Pos&) const;
    Pos operator-(const Pos&) const;
    Pos operator*(float) const;
    Pos operator/(float) const;
    bool inside(int, int) const;
    bool valid() const;

    static const Pos DIR[4];

    struct Hash {
        std::size_t operator()(const Pos& p) const;
    };
};

#endif
