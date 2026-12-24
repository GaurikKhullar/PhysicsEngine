#ifndef MOTION1D_HPP
#define MOTION1D_HPP

namespace physicsengine
{
    namespace kinematics
    {
        /* EQUATIONS OF MOTION */

        /* NON ACCELERATED MOTION */

        /**
         * @brief computes the displacement between two positions along a line: final_pos - initial_pos.
         *
         * the result is positive when the object ends up in the positive direction from where it started,
         * and negative otherwise. it is not the same as distance traveled, since the path is ignored.
         *
         * @param initial_pos the starting position.
         * @param final_pos the ending position.
         * @return the displacement from @p initial_pos to @p final_pos.
         */
        double displacement(double initial_pos, double final_pos);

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
        double final_velocity_time(double v_init, double acceleration, double time);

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
        double displacement_constant_acceleration(double v_init, double acceleration, double time);

        /**
         * @brief computes the final velocity from the displacement under constant acceleration.
         *
         * uses v^2 = v_init^2 + 2 * a * d, so the time is not needed.
         *
         * the velocity is only determined up to its sign, so this returns the non-negative root.
         * the caller must supply the direction of motion. returns NaN if v_init^2 + 2 * a * d is
         * negative, which means the object never reaches that displacement.
         *
         * @param v_init the initial velocity.
         * @param acceleration the constant acceleration.
         * @param disp the displacement over which the object accelerates.
         * @return the speed after traveling @p disp.
         */
        double final_velocity_displacement(double v_init, double acceleration, double disp);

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
        double displacement_average_velocity(double v_init, double v_final, double time);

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
        double displacement_final_velocity(double v_final, double acceleration, double time);
    }
}
#endif