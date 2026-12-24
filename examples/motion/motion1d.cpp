#include <physicsengine/kinematics/object.hpp>
#include <physicsengine/kinematics/semi_implicit_euler.hpp>
#include <cmath>
#include <raylib.h>





int main(){
    constexpr double dt = 1.0/60.0; // every sixty frames is one second elapsed
    InitWindow(800,600, "Bounce"); // width, hieght and title
    SetTargetFPS(60); // set fps traget to 60fps, thus 60 passes pass would be 1sec real world time

 physicsengine::object ball(false, 1, 2, {0, 100, 0}, {0, 0, 0}, {0, -9.81, 0});
    bool paused = false;
    /* basic structure for raylib animation 
    while(!WindowShouldClose()){
        BeginDrawing();
         ClearBackground(RAYWHITE);
         EndDrawing();
        }
        CloseWindow(); */
    
    while(!WindowShouldClose()){
        if (IsKeyPressed(KEY_P)) paused = !paused;
        if (!paused){
            semi_implicit_euler(ball, dt);
            if (ball.position.y < 0){
                ball.position.y = 0;
                ball.velocity.y = std::fabs(ball.velocity.y) * 0.5;           
            }
            if (ball.velocity.y < 1 && ball.position.y <=0) {
                ball.velocity.y = 0; 
                ball.is_stationary = true;
            }
            if (IsKeyPressed(KEY_SPACE)){
                ball.is_stationary = false;
                ball.position.y = 100;
                ball.velocity.y = 0;
            }
        }
        BeginDrawing();
         ClearBackground(RAYWHITE);

        DrawCircle(400, 550 - ball.position.y * 5, 10, RED); // coordinates on the window screen and radius and color
         EndDrawing();
        
    }
        CloseWindow();
}