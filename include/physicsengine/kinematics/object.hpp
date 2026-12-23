#ifndef OBJECT_HPP
#define OBJECT_HPP

#include <MathematicsEngine/include/mathengine/algebra/vectors/vec2d.hpp>
#include <cmath>

class object {
public:
    bool is_stationary;
    double mass;
    vec2d position;
    vec2d velocity;
    vec2d acceleration;

    object(bool s, double m, vec2d p, vec2d v, vec2d a) {
        is_stationary = s;
        mass = m;
        position = p;
        if (!is_stationary) velocity = v;
        acceleration = a;
    }

    double getKineticEnergy() const {
        return 0.5 * mass * get_magnitude_squared(velocity);
    }

   double getPotentialEnergy(const vec2d& g) const {
    return -mass * vec2d_dot_product(g, position); // dot product lets it handle any direction as long as g is uniform
}

double getMechanicalEnergy(const vec2d& g) const {
    return getPotentialEnergy(g) + getKineticEnergy();
}

};

#endif