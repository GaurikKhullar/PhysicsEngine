#ifndef PHYSICSENGINE_OBJECT_HPP
#define PHYSICSENGINE_OBJECT_HPP

#include <mathengine/algebra/vectors/vec2d.hpp>

namespace physicsengine
{
    class object
    {
    public:
        bool is_stationary;
        double mass;
        mathengine::vec2d position;
        mathengine::vec2d velocity;
        mathengine::vec2d acceleration;

        object(bool s, double m, mathengine::vec2d p, mathengine::vec2d v, mathengine::vec2d a)
        {
            is_stationary = s;
            mass = m;
            position = p;
            if (!is_stationary)
            {
                velocity = v;
                acceleration = a;
            }
        }

        double getKineticEnergy() const
        {
            return 0.5 * mass * get_magnitude_squared(velocity);
        }

        double getPotentialEnergy(const mathengine::vec2d &g) const
        {
            return -mass * vec2d_dot_product(g, position); // works for any uniform g
        }

        double getMechanicalEnergy(const mathengine::vec2d &g) const
        {
            return getPotentialEnergy(g) + getKineticEnergy();
        }
    };
} // namespace physicsengine

#endif