#include <PhysicsEngine/include/physicsengine/kinematics/motion1d.hpp>
#include <cassert>
#include <cmath>
#include <iostream>

/* assert has no tolerance for floating point, so wrap it. */
static bool near(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

static void test_displacement() {
    assert(near(displacement(2.0, 7.0), 5.0));
    assert(near(displacement(7.0, 2.0), -5.0));
    assert(near(displacement(4.0, 4.0), 0.0));
    assert(near(displacement(-3.0, 3.0), 6.0));
}

static void test_final_velocity_time() {
    assert(near(final_velocity_time(3.0, 2.0, 4.0), 11.0));
    assert(near(final_velocity_time(0.0, 9.81, 1.0), 9.81));
    assert(near(final_velocity_time(5.0, 0.0, 10.0), 5.0));    // no acceleration
    assert(near(final_velocity_time(10.0, -2.0, 5.0), 0.0));   // slows to a stop
    assert(near(final_velocity_time(3.0, 2.0, 0.0), 3.0));     // zero time
}

static void test_displacement_constant_acceleration() {
    assert(near(displacement_constant_acceleration(0.0, 9.81, 1.0), 4.905));
    assert(near(displacement_constant_acceleration(3.0, 2.0, 4.0), 28.0));
    assert(near(displacement_constant_acceleration(5.0, 0.0, 3.0), 15.0));
    assert(near(displacement_constant_acceleration(3.0, 2.0, 0.0), 0.0));
    assert(near(displacement_constant_acceleration(10.0, -2.0, 5.0), 25.0));
}

static void test_final_velocity_displacement() {
    assert(near(final_velocity_displacement(3.0, 2.0, 4.0), 5.0));
    assert(near(final_velocity_displacement(0.0, 9.81, 0.0), 0.0));
    assert(near(final_velocity_displacement(10.0, -2.0, 25.0), 0.0));
    assert(std::isnan(final_velocity_displacement(1.0, -2.0, 5.0)));  // unreachable
}

static void test_displacement_average_velocity() {
    assert(near(displacement_average_velocity(3.0, 11.0, 4.0), 28.0));
    assert(near(displacement_average_velocity(5.0, 5.0, 3.0), 15.0));
    assert(near(displacement_average_velocity(3.0, 11.0, 0.0), 0.0));
}

static void test_displacement_final_velocity() {
    assert(near(displacement_final_velocity(11.0, 2.0, 4.0), 28.0));
    assert(near(displacement_final_velocity(5.0, 0.0, 3.0), 15.0));
    assert(near(displacement_final_velocity(11.0, 2.0, 0.0), 0.0));
}

/* The three constant-acceleration displacement formulas must agree. */
static void test_formulas_agree() {
    const double v0[] = {0.0, 3.0, -4.0, 12.5};
    const double a[]  = {0.0, 2.0, -9.81, 0.5};
    const double t[]  = {0.0, 1.0, 4.0, 7.3};

    for (double v : v0) {
        for (double acc : a) {
            for (double time : t) {
                double vf = final_velocity_time(v, acc, time);
                double d1 = displacement_constant_acceleration(v, acc, time);
                double d2 = displacement_average_velocity(v, vf, time);
                double d3 = displacement_final_velocity(vf, acc, time);
                assert(near(d1, d2, 1e-9));
                assert(near(d1, d3, 1e-9));
            }
        }
    }
}

/* v^2 = v0^2 + 2ad should match the speed from the time-based equations. */
static void test_velocity_consistency() {
    double v0 = 3.0, acc = 2.0, time = 4.0;
    double d  = displacement_constant_acceleration(v0, acc, time);
    double vf = final_velocity_time(v0, acc, time);
    assert(near(final_velocity_displacement(v0, acc, d), std::fabs(vf)));
}

#define RUN(test) do { test(); std::cout << "pass " #test "\n"; } while (0)

int main() {
    RUN(test_displacement);
    RUN(test_final_velocity_time);
    RUN(test_displacement_constant_acceleration);
    RUN(test_final_velocity_displacement);
    RUN(test_displacement_average_velocity);
    RUN(test_displacement_final_velocity);
    RUN(test_formulas_agree);
    RUN(test_velocity_consistency);
    std::cout << "all tests passed\n";
    return 0;
}