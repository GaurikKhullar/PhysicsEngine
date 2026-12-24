#ifndef PHYSICSENGINE_OBJECT_HPP
#define PHYSICSENGINE_OBJECT_HPP

#include <mathengine/algebra/vectors/vec2d.hpp>
#include <mathengine/algebra/vectors/vec3d.hpp>

namespace physicsengine
{
    class object
    {
    public:
        bool is_stationary;
        double mass;

        int dimensions;

        mathengine::vectors::vec3d position;
        mathengine::vectors::vec3d velocity;
        mathengine::vectors::vec3d acceleration;

        object(bool s, double m, int dim, mathengine::vectors::vec3d p, mathengine::vectors::vec3d v, mathengine::vectors::vec3d a)
        {
            is_stationary = s;
            mass = m;
            dimensions = dim;
            position = p;

            if (!is_stationary)
            {
                velocity = v;
                acceleration = a;
            }

            if (dimensions == 2)
            {
                position.z = 0.0;
                velocity.z = 0.0;
                acceleration.z = 0.0;
            }
        }

        double getKineticEnergy() const
        {
            return 0.5 * mass * mathengine::vectors::get_magnitude_squared(velocity);
        }

        double getPotentialEnergy(mathengine::vectors::vec3d g) const
        {
            if (dimensions == 2)
            {
                g.z = 0.0;
            }
            return -mass * mathengine::vectors::vec3d_dot_product(g, position);
        }

        double getMechanicalEnergy(mathengine::vectors::vec3d g) const
        {
            return getPotentialEnergy(g) + getKineticEnergy();
        }
    };
}

#endif