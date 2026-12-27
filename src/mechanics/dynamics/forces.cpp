#include <physicsengine/core/object.hpp>
#include <physicsengine/mechanics/dynamics/forces.hpp>
#include <mathengine/mathengine_functions.hpp>

namespace physicsengine
{
    namespace forces
    {

        vec gravitation_force(const object &a, const object &b)
        {
            vec d = mathengine::vectors::vec3d_diff(b.position, a.position);
            double r_squared = mathengine::vectors::get_magnitude_squared(d);

            if (r_squared == 0.0)
                return {0.0, 0.0, 0.0};

            double magnitude = constants::GRAVITATION * a.mass * b.mass / r_squared;

            // d / |d| is the unit direction
            return mathengine::vectors::mul_vec_scal(d, magnitude / mathengine::r_sqrt(r_squared));
        }

        vec normal_force(const vec &force, const vec &surface_normal)
        {
            if (mathengine::vectors::get_magnitude_squared(surface_normal) == 0)
                return {0, 0, 0};
            vec normal = mathengine::vectors::vec3d_normalize(surface_normal);
            double dot = mathengine::vectors::vec3d_dot_product(force, normal);
            if (dot >= 0)
                return {0, 0, 0}; // force is parallel to the surface or pulling away
            return mathengine::vectors::mul_vec_scal(normal, -dot);
        }

        vec static_friction(const vec &applied, const vec &normal, double mu_s)
        {
            double app = mathengine::vectors::get_magnitude(applied); // get the magnitude of the applied force
            if (app == 0.0)
                return {0, 0, 0};                                             // nothing to resist
            double f_max = mu_s * mathengine::vectors::get_magnitude(normal); // get the maximum static friction possible
            double f_fric = mathengine::minimum(app, f_max);

            return mathengine::vectors::mul_vec_scal(applied, -f_fric / app);
        }

        vec kinetic_friction(const object &a, const vec &normal, double mu_k)
        {
            double speed = mathengine::vectors::get_magnitude(a.velocity);
            if (speed == 0.0)
                return {0, 0, 0}; // not moving, so no kinetic friction
            double f_fric = mu_k * mathengine::vectors::get_magnitude(normal);

            return mathengine::vectors::mul_vec_scal(a.velocity, -f_fric / speed);
        }

        vec spring_force(const object &a, const vec &anchor, double rest_length, double k)
        {
            vec disp_vec = mathengine::vectors::vec3d_diff(a.position, anchor); // get the displacemnt from intial position
            double length = mathengine::vectors::get_magnitude(disp_vec); // get the length of displacement
            if (length == 0.0)
                return {0, 0, 0}; // no direction to push in

            double stretch = length - rest_length;
            return mathengine::vectors::mul_vec_scal(disp_vec, -k * stretch / length);
        }
    }
}
