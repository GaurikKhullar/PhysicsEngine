#include <physicsengine/core/object.hpp>
#include <physicsengine/core/constants.hpp>
#include <physicsengine/core/stormer_verlet.hpp>
#include <physicsengine/mechanics/dynamics/forces.hpp>
#include <physicsengine/mechanics/kinematics/motion.hpp>
#include <physicsengine/mechanics/dynamics/energy.hpp>
#include <mathengine/algebra/vectors/vec3d.hpp>
#include <mathengine/mathengine_conversions.hpp>
#include <mathengine/trigonometry/trig.hpp>
#include <mathengine/mathengine_functions.hpp>
#include <raylib.h>

/* THIS FILE IS THE SAME CODE AS RHE MOON_ORBIT-EULER.CPP BUT REPLACES EULERS METHOD WITH STORMER-VERLET, EVERYTHING ELSE IS THE EXACT SAME CODE */
/* STORMER-VERLET PRODUCES NOTICIBLY LESS DRIFT FROM TRUE VALUES THUS KEEPING THE OBJECTS MOTION (IN THIS CASE THE MOON'S ORBIT) MORE STABLE */

/* HELPER FUNCTION TO TRANSLATE MY COORDINATE CONVENTIONS TO RAYLIB */
static Vector3 toRaylib(const mathengine::vectors::vec3d &v)
{
    return {(float)v.x, (float)v.z, (float)-v.y};
}

// calculates the mechanical energy of the moon at each step
static double energy(const physicsengine::object &moon, const physicsengine::object &earth)
{
    double kinetic = physicsengine::energy::kinetic_energy(moon.mass, moon.velocity);
    double potential = physicsengine::energy::orbital_potential_energy(
        moon.mass, earth.mass, mathengine::vectors::get_magnitude(moon.position));
    return physicsengine::energy::mechanical_energy(kinetic, potential);
}

int main()
{
    constexpr double dt = 100.0; // 100 s per step, 20 steps per frame at 60 FPS = 120,000x real time
    double elapsed = 0;          // this will track dt increments to show the results in determined units
    constexpr double scale = 1 / 2e6;

    mathengine::vectors::vec3d zero(0, 0, 0); // a zero vector to avoid repetition

    double tilt = mathengine::conversions::convert_degrees_to_radians(5.0);
    /* the next two variables are needed as moons orbit is elliptical and also, titled */
    mathengine::vectors::vec3d perigee_velocity(0, 1082 * mathengine::trigonometry::cosine(tilt), 1082 * mathengine::trigonometry::sine(tilt)); // the perigee velocity 1082; velocity when closest to earth, from wikipedia
    mathengine::vectors::vec3d perigee_distance(3.633e8, 0, 0);                                                                                 // the perigee distance; distance when closest to earth, from wikipedia

    /* create a 3D camera element, from raylib and setup */
    Camera3D camera = {};
    camera.projection = CAMERA_PERSPECTIVE;
    camera.position = {500, 0, 0};
    camera.target = {0, 0, 0};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f; // a 45° field of vision

    physicsengine::object earth(true, physicsengine::constants::MASS_EARTH, 3, zero, zero, zero, zero);
    physicsengine::object moon(false, physicsengine::constants::MASS_MOON, 3, perigee_distance, perigee_velocity, zero, zero); // the acceleration and force are intially set to zero as they are updated in the timestep

    /* to pause and unpause the simulation */
    bool paused = false;

    // added initial calculated acceleration for a proper verlet
    moon.clearForces();
    moon.applyForce(physicsengine::forces::gravitation_force(moon, earth));
    moon.updateAcceleration();

    const double initial_energy = energy(moon, earth); // to track the errors for visual evidence of Verlet method's error reduction comapred to Euler's
    double peak_error = 0;

    InitWindow(1000, 1000, "Moon's Orbit: Earth");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

        BeginDrawing();

        if (IsKeyPressed(KEY_P))
            paused = !paused; // pause and unpause by pressing 'p'

        if (!paused)
        {
            for (int steps = 0; steps < 20; steps++)
            {
                physicsengine::verlet_position(moon, dt);

                moon.clearForces();
                moon.applyForce(physicsengine::forces::gravitation_force(moon, earth));
                moon.updateAcceleration();

                physicsengine::verlet_velocity(moon, dt);
                elapsed += dt;
                peak_error = mathengine::maximum(peak_error, mathengine::absolute((energy(moon, earth) - initial_energy) / initial_energy)); // updating the peak error each step
            }
        }
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);
        DrawSphere({0, 0, 0}, 2 * physicsengine::constants::RADIUS_EARTH * scale, BLUE); // the times 4 is to make the spheres easily visbile without imapcting the underlying physics
        DrawSphere(toRaylib(mathengine::vectors::mul_vec_scal(moon.position, scale)), 2 * physicsengine::constants::RADIUS_MOON * scale, GRAY);
        DrawGrid(100, 50.0f);

        EndMode3D();
        DrawText(TextFormat("Elapsed: %.1f days", elapsed / 86400.0), 10, 400, 20, DARKGRAY);
        DrawText(TextFormat("Peak energy error: %.2e", peak_error), 10, 430, 20, DARKGRAY);
        EndDrawing();
    }
    CloseWindow();

    return 0;
}
