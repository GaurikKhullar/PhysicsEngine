#ifndef PHYSICSENGINE_KINEMATICS_MOTION_HPP
#define PHYSICSENGINE_KINEMATICS_MOTION_HPP

#include <mathengine/algebra/vectors/vec3d.hpp>

namespace physicsengine
{
    namespace kinematics
    {
        /* EQUATIONS OF MOTION */

        /* NON ACCELERATED MOTION */

        /**
         * @brief computes the displacement between two positions in space: final_pos - initial_pos.
         *
         * the result points from the starting position to the ending position. it is not the same
         * as distance traveled, since the path is ignored.
         *
         * @param initial_pos the starting position.
         * @param final_pos the ending position.
         * @return the displacement from @p initial_pos to @p final_pos.
         */
        mathengine::vectors::vec3d displacement(mathengine::vectors::vec3d initial_pos, mathengine::vectors::vec3d final_pos);

        /* CONSTANT ACCELERATED MOTION */

        /**
         * @brief computes the final velocity under constant acceleration: v_init + a * t.
         *
         * only valid when the acceleration stays constant for the whole time interval.
         *
         * @param v_init the initial velocity.
         * @param acceleration the constant acceleration.
         * @param time the elapsed time.
         * @return the velocity after @p time.
         */
        mathengine::vectors::vec3d final_velocity_time(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d acceleration, double time);

        /**
         * @brief computes the displacement under constant acceleration: v_init * t + 0.5 * a * t^2.
         *
         * only valid when the acceleration stays constant for the whole time interval.
         *
         * @param v_init the initial velocity.
         * @param acceleration the constant acceleration.
         * @param time the elapsed time.
         * @return the displacement after @p time.
         */
        mathengine::vectors::vec3d displacement_constant_acceleration(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d acceleration, double time);

        /**
         * @brief computes the final speed from the displacement under constant acceleration.
         *
         * uses |v|^2 = |v_init|^2 + 2 * (a . d), so the time is not needed.
         *
         * this equation does not give a direction, so only the speed is returned. returns NaN if
         * the value under the root is negative. @p disp must be a displacement the motion actually
         * reaches, which this function does not check.
         *
         * @param v_init the initial velocity.
         * @param acceleration the constant acceleration.
         * @param disp the displacement over which the object accelerates.
         * @return the speed at displacement @p disp.
         */
        double final_velocity_displacement(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d acceleration, mathengine::vectors::vec3d disp);

        /**
         * @brief computes the displacement from the average velocity: 0.5 * (v_init + v_final) * t.
         *
         * only valid when the acceleration stays constant for the whole time interval.
         *
         * @param v_init the initial velocity.
         * @param v_final the final velocity.
         * @param time the elapsed time.
         * @return the displacement after @p time.
         */
        mathengine::vectors::vec3d displacement_average_velocity(mathengine::vectors::vec3d v_init, mathengine::vectors::vec3d v_final, double time);

        /**
         * @brief computes the displacement from the final velocity: v_final * t - 0.5 * a * t^2.
         *
         * the same as the usual displacement equation, but written in terms of the final velocity
         * instead of the initial one. only valid when the acceleration stays constant.
         *
         * @param v_final the final velocity.
         * @param acceleration the constant acceleration.
         * @param time the elapsed time.
         * @return the displacement over @p time.
         */
        mathengine::vectors::vec3d displacement_final_velocity(mathengine::vectors::vec3d v_final, mathengine::vectors::vec3d acceleration, double time);
    }
}
#endif