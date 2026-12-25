#ifndef STORMER_VERLET_HPP
#define STORMER_VERLET_HPP

#include <physicsengine/core/object.hpp>
#include <mathengine/algebra/vectors/vec3d.hpp>
#include <physicsengine/mechanics/dynamics/forces.hpp>

namespace physicsengine
{
    // THE LOGIC BEHIND IT
    // verlet_position(obj, dt)
    //     obj.previous_acceleration = obj.acceleration
    //     obj.position = obj.position + obj.velocity * dt + 0.5 * obj.acceleration * dt * dt

    // (clear forces, apply forces, update_acceleration)

    // verlet_velocity(obj, dt)
    //     obj.velocity = obj.velocity + 0.5 * (obj.previous_acceleration + obj.acceleration) * dt
    void verlet_position(object &o, double dt)
    {
        if (o.is_stationary)
            return;
        o.previous_acceleration = o.acceleration;
        o.position = mathengine::vectors::vec3d_sum(mathengine::vectors::vec3d_sum(o.position, mathengine::vectors::mul_vec_scal(o.velocity, dt)), mathengine::vectors::mul_vec_scal(o.acceleration, 0.5 * dt * dt));
    }

    void verlet_velocity(object &o, double dt)
    {
        if (o.is_stationary)
            return;

        o.velocity = mathengine::vectors::vec3d_sum(o.velocity, mathengine::vectors::mul_vec_scal(mathengine::vectors::mul_vec_scal(mathengine::vectors::vec3d_sum(o.previous_acceleration, o.acceleration), dt), 0.5));
    }

}
#endif