#ifndef CS_CURVE_HPP
#define CS_CURVE_HPP

struct Curve {
    const double mn = 0, mx = 1, k = 0;

    Curve(double = 0, double = 1, double = 0);
    bool operator()();
    bool operator()(double);

    static Curve Linear(double, double);
    static Curve Decelerate(double, double);
    static Curve Accelerate(double, double);
};

#endif
