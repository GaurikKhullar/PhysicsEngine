#include <physicsengine/mechanics/kinematics/motion.hpp>
#include <physicsengine/core/object.hpp>
#include <mathengine/mathengine_constants.hpp>
#include <mathengine/mathengine_functions.hpp>

namespace physicsengine
{
    namespace kinematics
    {
        using vec = mathengine::vectors::vec3d;

        vec displacement(vec initial_pos, vec final_pos)
        {
            return vec3d_diff(final_pos, initial_pos);
        }

        vec final_velocity_time(vec v_init, vec acceleration, double time)
        {
            return vec3d_sum(v_init, mul_vec_scal(acceleration, time));
        }

        vec displacement_constant_acceleration(vec v_init, vec acceleration, double time)
        {
            return vec3d_sum(mul_vec_scal(v_init, time), mul_vec_scal(acceleration, 0.5 * time * time));
        }

        double final_velocity_displacement(vec v_init, vec acceleration, vec disp)
        {
            return mathengine::r_sqrt(get_magnitude_squared(v_init) + 2.0 * vec3d_dot_product(acceleration, disp));
        }

        vec displacement_average_velocity(vec v_init, vec v_final, double time)
        {
            return mul_vec_scal(vec3d_sum(v_init, v_final), 0.5 * time);
        }

        vec displacement_final_velocity(vec v_final, vec acceleration, double time)
        {
            return vec3d_diff(mul_vec_scal(v_final, time), mul_vec_scal(acceleration, 0.5 * time * time));
        }

        vec centripetal_acceleration(const object &o, const vec &center)
        {
            vec to_center = mathengine::vectors::vec3d_diff(center, o.position);
            double radius = mathengine::vectors::get_magnitude(to_center);
            if (radius == 0)
                return {0, 0, 0};
            double v_squared = mathengine::vectors::get_magnitude_squared(o.velocity);
            vec direction = mathengine::vectors::vec3d_normalize(to_center);
            return mathengine::vectors::mul_vec_scal(direction, v_squared / radius);
        }

        double time_period(const object &o, double radius)
        {
            double speed = mathengine::vectors::get_magnitude(o.velocity);
            if (speed == 0.0)
                throw std::invalid_argument("object must be moving to have a period");

            return (2 * mathengine::constants::kPi * radius) / speed;
        }

        double frequency(const object &o, double radius){
            return 1/time_period(o, radius);
        }
    }
}