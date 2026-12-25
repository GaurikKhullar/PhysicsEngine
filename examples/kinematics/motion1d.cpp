#include <physicsengine/core/object.hpp>
#include <physicsengine/core/semi_implicit_euler.hpp>
#include <cmath>
#include <raylib.h>

int main()
{
    constexpr double dt = 1.0 / 60.0; // every sixty frames is one second elapsed
    double elapsed = 0;
    InitWindow(800, 600, "MOTION 1D (X-AXIS)(GRAVITY ALONG X-AXIS)"); // width, hieght and title
    SetTargetFPS(60);               // set fps traget to 60fps, thus 60 passes pass would be 1sec real world time
    mathengine::vectors::vec3d zero_v = {0, 0, 0};
    mathengine::vectors::vec3d g = {9.81, 0, 0};
    physicsengine::object ball(false, 1, 1, {100, 0, 0}, {0, 0, 0}, g, zero_v);
    bool paused = false;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        if (IsKeyPressed(KEY_P))
            paused = !paused;
        if (!paused)
        {
            physicsengine::semi_implicit_euler(ball, dt);
            elapsed += dt;
            if (ball.position.x > 790)
            {
                ball.position.x = 780;
                ball.velocity = mathengine::vectors::mul_vec_scal(ball.velocity, -0.7);
            }
        }
        DrawCircle(ball.position.x, 300, 10, RED); // coordinates on the window screen and radius and color
        DrawLine(790, 10, 790, 590, RED);
        DrawText(TextFormat("Kinetic: %.1f J", ball.getKineticEnergy()), 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Elapsed: %.1f s", elapsed), 10, 85, 20, DARKGRAY);
        DrawText(TextFormat("Position: <%.1f, %.1f, %.1f> m", ball.position.x, ball.position.y, ball.position.z), 10, 110, 20, DARKGRAY);
        DrawText(TextFormat("Velocity: <%.1f, %.1f, %.1f> m/s", ball.velocity.x, ball.velocity.y, ball.velocity.z), 10, 135, 20, DARKGRAY);
        DrawText(TextFormat("Acceleration: <%.2f, %.2f, %.2f> m/s^2", ball.acceleration.x, ball.acceleration.y, ball.acceleration.z), 10, 160, 20, DARKGRAY);

        EndDrawing();
    }
    CloseWindow();
}