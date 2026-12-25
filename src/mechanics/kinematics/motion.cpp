#include <cmath>
#include <physicsengine/mechanics/kinematics/motion.hpp>

namespace physicsengine
{
    namespace kinematics
    {
        mathengine::vectors::vec3d displacement(mathengine::vectors::vec3d initial_pos, mathengine::vectors::vec3d final_pos)
        {
            return vec3d_diff(final_pos, initial_pos);
        }

        mathengine::vectors::vec3d final_velocity_time(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d acceleration, double time)
        {
            return vec3d_sum(v_init, mul_vec_scal(acceleration, time));
        }

        mathengine::vectors::vec3d displacement_constant_acceleration(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d acceleration, double time)
        {
            return vec3d_sum(mul_vec_scal(v_init, time), mul_vec_scal(acceleration, 0.5 * time * time));
        }

        double final_velocity_displacement(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d acceleration, mathengine::vectors::vec3d disp)
        {
            return std::sqrt(get_magnitude_squared(v_init) + 2.0 * vec3d_dot_product(acceleration, disp));
        }

        mathengine::vectors::vec3d displacement_average_velocity(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d v_final, double time)
        {
            return mul_vec_scal(vec3d_sum(v_init, v_final), 0.5 * time);
        }

        mathengine::vectors::vec3d displacement_final_velocity(mathengine::vectors::vec3d v_final, mathengine::vectors::vec3d acceleration, double time)
        {
            return vec3d_diff(mul_vec_scal(v_final, time), mul_vec_scal(acceleration, 0.5 * time * time));
        }
    }
}