#ifndef PHYSICSENGINE_FORCES_HPP
#define PHYSICSENGINE_FORCES_HPP

#include <mathengine/algebra/vectors/vec3d.hpp>
#include <physicsengine/core/object.hpp>
#include <physicsengine/core/constants.hpp>
#include <physicsengine/mechanics/kinematics/motion.hpp>

namespace physicsengine
{
    namespace forces
    {
        using vec = mathengine::vectors::vec3d;

        /**
         * @brief computes the gravitational force on a due to b, using newton's law of gravitation.
         *
         * the result points from a towards b, with magnitude G * m_a * m_b / r^2. the force on b
         * is equal and opposite. the two positions must not be the same(i.e. r > 0).
         *
         * @param a the object the force acts on.
         * @param b the object doing the pulling.
         * @return the force on @p a in newtons.
         */
        vec gravitation_force(const object &a, const object &b);

        /**
         * @brief computes the normal force a surface exerts on an object pressed against it.
         *
         * only the part of the force pushing into the surface is cancelled. if the force points
         * along or away from the surface, the result is zero. works for flat and inclined surfaces.
         *
         * @param force the net force on the object, excluding the normal force and friction.
         * @param surface_normal a vector pointing out of the surface. it must not be zero.
         * @return the normal force in newtons, along @p surface_normal.
         */
        vec normal_force(const vec &force, const vec &surface_normal);

        /**
         * @brief computes the static friction that resists an applied force on a surface.
         *
         * friction cancels the applied force up to a maximum of mu_s * |normal|. if the applied
         * force is larger, the maximum is returned and the object should start sliding.
         *
         * @param applied the force along the surface trying to move the object.
         * @param normal the normal force from the surface.
         * @param mu_s the coefficient of static friction.
         * @return the friction force, opposite to @p applied.
         */
        vec static_friction(const vec &applied, const vec &normal, double mu_s);

        /**
         * @brief computes the kinetic friction on an object sliding along a surface.
         *
         * the result opposes the velocity, with magnitude mu_k * |normal|. an object that is not
         * moving experiences no kinetic friction.
         *
         * @param a the sliding object.
         * @param normal the normal force from the surface.
         * @param mu_k the coefficient of kinetic friction.
         * @return the friction force, or zero if @p a is at rest.
         */
        vec kinetic_friction(const object &a, const vec &normal, double mu_k);

        /**
         * @brief computes the force of a spring on an object, using hooke's law.
         *
         * the spring runs from the anchor to the object. it pulls the object in when stretched
         * and pushes it out when compressed. damping is ignored.
         *
         * @param a the object attached to the spring.
         * @param anchor the position of the spring's fixed end.
         * @param rest_length the length of the spring when relaxed.
         * @param k the spring constant in N/m.
         * @return the spring force on @p a in newtons.
         */
        vec spring_force(const object &a, const vec &anchor, double rest_length, double k);

    }
}

#endif