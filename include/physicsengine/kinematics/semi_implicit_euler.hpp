#ifndef SEMI_IMPLICIT_EULER_HPP
#define SEMI_IMPLICIT_EULER_HPP

#include <physicsengine/kinematics/object.hpp>
#include <mathengine/algebra/vectors/vec2d.hpp>
#include <mathengine/algebra/vectors/vec3d.hpp>

namespace physicsengine
{
    inline void semi_implicit_euler(object &o, double dt)
    {
        // dont bother for stationary objects
        if (o.is_stationary)
            return;
        // update velocity using acceleration
        o.velocity = mathengine::vectors::vec3d_sum(o.velocity, mathengine::vectors::mul_vec_scal(o.acceleration, dt));
        // update position with the new velocity
        o.position = mathengine::vectors::vec3d_sum(o.position, mathengine::vectors::mul_vec_scal(o.velocity, dt));
    }
}
#endif