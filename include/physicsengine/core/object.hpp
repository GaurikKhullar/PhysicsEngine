#ifndef PHYSICSENGINE_OBJECT_HPP
#define PHYSICSENGINE_OBJECT_HPP

#include <mathengine/algebra/vectors/vec3d.hpp>
#include <stdexcept>

namespace physicsengine
{
    using vec = mathengine::vectors::vec3d;
    class object
    {
    public:
        bool is_stationary;
        double mass;

        int dimensions;

        vec position;
        vec velocity;
        vec acceleration;
        vec previous_acceleration; // an extra member for stomer-verlet 
        vec force;

        object(bool s, double m, int dim, vec p, vec v, vec a, vec f)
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
                previous_acceleration = a;
                force = f;
            }
            else
            {
                zero(velocity);
                zero(acceleration);
                zero(previous_acceleration);
                zero(force);
            }

            constrain(position);
            constrain(velocity);
            constrain(acceleration);
            constrain(previous_acceleration);
            constrain(force);
        }

        double getKineticEnergy() const
        {
            return 0.5 * mass * mathengine::vectors::get_magnitude_squared(velocity);
        }

        double getPotentialEnergy(vec g) const
        {
            constrain(g);
            return -mass * mathengine::vectors::vec3d_dot_product(g, position);
        }

        double getMechanicalEnergy(vec g) const
        {
            return getPotentialEnergy(g) + getKineticEnergy();
        }

        vec getLinearMomentum() const
        {
            return mathengine::vectors::mul_vec_scal(velocity, mass);
        }

        void applyForce(const vec &f_applied)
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
        static void zero(vec &v)
        {
            v.x = v.y = v.z = 0;
        }

        void constrain(vec &u) const
        {
            if (dimensions == 1)
                u.y = u.z = 0;
            if (dimensions == 2)
                u.z = 0.0;
        }
    };
}

#endif