#include <physicsengine/kinematics/object.hpp>
#include <physicsengine/kinematics/semi_implicit_euler.hpp>
#include <cmath>
#include <raylib.h>

// using this move my vector convention to raylibs, raylibs kind of annoying if I dare say so myself. As a math junkie, this grinds my gears.

static Vector3 toRaylib(const mathengine::vectors::vec3d &v)
{
    return {(float)v.x, (float)v.z, (float)-v.y};
}

int main()
{
    InitWindow(800, 600, "Bounce 3D");
    SetTargetFPS(60);

    Camera3D camera = {};

    constexpr double dt = 1.0 / 60.0;
    double elapsed = 0;
    const mathengine::vectors::vec3d g{0.0, 0.0, -9.81};
    // here, x goes left to right, y goes away, z up
    physicsengine::object ball(false, 1, 3, {-100, 200, 50}, {20, -50, 0}, {0, 0, -9.81}); // gravity is down, thus z axis, instead of y

    // where the camera sits in the world, in raylib's axes (x right, y up, z toward you)
    // raylibs axes are differet from mine with y pointing up instead of z
    camera.position = {0.0f, 50.0f, 150.0f};

    // the point the camera looks at
    camera.target = {0.0f, 50.0f, 0.0f};

    // which way is "up" on screen, used raylibs convention against my pride
    camera.up = {0.0f, 1.0f, 0.0f};

    // field of view in degrees
    camera.fovy = 45.0f;

    // perspective: far things look smaller
    camera.projection = CAMERA_PERSPECTIVE;

    const double eye_y = -camera.position.z;
    bool paused = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        if (IsKeyPressed(KEY_P)) paused = !paused;
        if (!paused)
        {
            physicsengine::semi_implicit_euler(ball, dt);

            if (!ball.is_stationary)
            {
                elapsed += dt;
            }

            if (ball.position.y <= eye_y + 10.0) // stop 10 units in front of the camera
                ball.is_stationary = true;
            if (ball.position.z < 3.0)
            {
                ball.position.z = 3.0;
                ball.velocity.z = std::fabs(ball.velocity.z);
            }
        }
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(100, 5.0); // how many lines and how far apart in the grid for visual reference
        DrawSphere(toRaylib(ball.position), 3.0f, RED);
        EndMode3D();
        DrawText(TextFormat("Kinetic: %.1f J", ball.getKineticEnergy()), 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Potential: %.1f J", ball.getPotentialEnergy(g)), 10, 35, 20, DARKGRAY);
        DrawText(TextFormat("Mechanical: %.1f J", ball.getMechanicalEnergy(g)), 10, 60, 20, DARKGRAY);
        DrawText(TextFormat("Elapsed: %.1f s", elapsed), 10, 85, 20, DARKGRAY);
        DrawText(TextFormat("Position: <%.1f, %.1f, %.1f> m", ball.position.x, ball.position.y, ball.position.z), 10, 110, 20, DARKGRAY);
        DrawText(TextFormat("Velocity: <%.1f, %.1f, %.1f> m/s", ball.velocity.x, ball.velocity.y, ball.velocity.z), 10, 135, 20, DARKGRAY);
        DrawText(TextFormat("Acceleration: <%.2f, %.2f, %.2f> m/s^2", ball.acceleration.x, ball.acceleration.y, ball.acceleration.z), 10, 160, 20, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
}