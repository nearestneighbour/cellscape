#include <cmath>
#include <cstdlib>

#include "Curve.hpp"

Curve::Curve(double mn, double mx, double k) : mn(mn), mx(mx), k(k) {}

// Bifractal curve with beta fixed at 0.5
//    k in the interval (0,1)
//    k = 0: linear
//    k > 0: rises quickly
//    k < 0: rises slowly
// Reference: https://www.mdpi.com/2227-9091/10/10/184
double Curve::operator()() {
    x = x / (mx - mn) - mn;
    double x = static_cast<double>(rand()) / RAND_MAX;
    double y = 0.5 * (1 - pow(1-x, (1+k)/(1-k)) + pow(x, (1-k)/(1+k)));
    return (y + mn) * (mx - mn);
}

bool Curve::operator()(double x) {
    x = x / (mx - mn) - mn;
    x = 0.5 * (1 - pow(1-x, (1+k)/(1-k)) + pow(x, (1-k)/(1+k)));
    return x > static_cast<double>(rand()) / RAND_MAX;
}

Curve Curve::Linear(double mn, double mx) {
    return Curve(mn, mx, 0);
}

Curve Curve::Decelerate(double mn, double mx) {
    return Curve(mn, mx, 0.6);
}

Curve Curve::Accelerate(double mn, double mx) {
    return Curve(mn, mx, -0.6);
}
