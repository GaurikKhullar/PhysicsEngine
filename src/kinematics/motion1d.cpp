#include <cmath>
#include <physicsengine/kinematics/motion1d.hpp>

namespace physicsengine
{
    namespace kinematics
    {
        double displacement(double initial_pos, double final_pos)
        {
            return final_pos - initial_pos;
        }

        double final_velocity_time(double v_init, double acceleration, double time)
        {
            return v_init + acceleration * time;
        }

        double displacement_constant_acceleration(double v_init, double acceleration, double time)
        {
            return v_init * time + 0.5 * acceleration * time * time;
        }

        double final_velocity_displacement(double v_init, double acceleration, double disp)
        {
            return std::sqrt(v_init * v_init + 2.0 * acceleration * disp);
        }

        double displacement_average_velocity(double v_init, double v_final, double time)
        {
            return 0.5 * (v_init + v_final) * time;
        }

        double displacement_final_velocity(double v_final, double acceleration, double time)
        {
            return v_final * time - 0.5 * acceleration * time * time;
        }

    }
}