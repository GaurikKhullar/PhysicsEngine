#ifndef PHYSICSENGINE_OBJECT_HPP
#define PHYSICSENGINE_OBJECT_HPP

#include <mathengine/algebra/vectors/vec3d.hpp>
#include <stdexcept>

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
        mathengine::vectors::vec3d force;

        object(bool s, double m, int dim, mathengine::vectors::vec3d p, mathengine::vectors::vec3d v, mathengine::vectors::vec3d a, mathengine::vectors::vec3d f)
        {
            is_stationary = s;

            if (m <= 0)
                throw std::invalid_argument("mass can not be negative or zero");
            else
                mass = m;

            if (dim != 1 && dim != 2 && dim != 3)
                throw std::invalid_argument("dimensions must be 1, 2 or 3");
            else
                dimensions = dim;

            position = p;

            if (!is_stationary)
            {
                velocity = v;
                acceleration = a;
                force = f;
            }
            else
            {
                zero(velocity);
                zero(acceleration);
                zero(force);
            }

            constrain(position);
            constrain(velocity);
            constrain(acceleration);
            constrain(force);
        }

        double getKineticEnergy() const
        {
            return 0.5 * mass * mathengine::vectors::get_magnitude_squared(velocity);
        }

        double getPotentialEnergy(mathengine::vectors::vec3d g) const
        {
            constrain(g);
            return -mass * mathengine::vectors::vec3d_dot_product(g, position);
        }

        double getMechanicalEnergy(mathengine::vectors::vec3d g) const
        {
            return getPotentialEnergy(g) + getKineticEnergy();
        }

        mathengine::vectors::vec3d getLinearMomentum() const
        {
            return mathengine::vectors::mul_vec_scal(velocity, mass);
        }

        void applyForce(const mathengine::vectors::vec3d &f_applied)
        {
            if (is_stationary)
                return;
            force = mathengine::vectors::vec3d_sum(force, f_applied);
            constrain(force);
        }
        void clearForces()
        {
            zero(force);
        }

        void updateAcceleration(){
            if (is_stationary) return;
            acceleration = mathengine::vectors::mul_vec_scal(force, 1.0/mass); /* f = ma, thus a = f * 1/m */
            constrain(acceleration);
        }

    private:
        static void zero(mathengine::vectors::vec3d &v)
        {
            v.x = v.y = v.z = 0;
        }

        void constrain(mathengine::vectors::vec3d &u) const
        {
            if (dimensions == 1)
                u.y = u.z = 0;
            if (dimensions == 2)
                u.z = 0.0;
        }
    };
}

#endif