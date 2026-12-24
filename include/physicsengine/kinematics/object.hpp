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
        mathengine::vectors::vec2d position;
        mathengine::vectors::vec2d velocity;
        mathengine::vectors::vec2d acceleration;

        object(bool s, double m, mathengine::vectors::vec2d p, mathengine::vectors::vec2d v, mathengine::vectors::vec2d a)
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
            return 0.5 * mass * mathengine::vectors::get_magnitude_squared(velocity);
        }

        double getPotentialEnergy(const mathengine::vectors::vec2d &g) const
        {
            return -mass * mathengine::vectors::vec2d_dot_product(g, position); // works for any uniform g
        }

        double getMechanicalEnergy(const mathengine::vectors::vec2d &g) const
        {
            return getPotentialEnergy(g) + getKineticEnergy();
        }
    };
} // namespace physicsengine

#endif