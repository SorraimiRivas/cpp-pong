#include <raylib.h>

auto Green = Color{38, 185, 154, 255};
auto Dark_Green = Color{20, 160, 133, 255};
auto Light_Green = Color{129, 204, 154, 255};
auto Yellow = Color{243, 213, 91, 255};
auto Opaque_White = Color{255, 255, 255, 100};

int player_score = 0;
int cpu_score = 0;

class Ball {
public:
    float x, y;
    float width, height;
    int speed_x, speed_y;
    int radius;

    void Draw() {
        DrawCircle(x, y, radius, Yellow);
    }

    void Update() {
        x += speed_x;
        y += speed_y;

        if (y + radius >= GetScreenHeight() || y - radius <= 0) {
            speed_y *= -1;
        }

        if (x + radius >= GetScreenWidth()) {
            cpu_score++;
            ResetBall();
        }

        if (x - radius <= 0) {
            player_score++;
            ResetBall();
        }
    }

    void ResetBall() {
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;

        int speed_choices[2] = {1, -1};

        speed_x *= speed_choices[GetRandomValue(0, 1)];
        speed_y *= speed_choices[GetRandomValue(0, 1)];
    }
};

class Paddle {
protected:
    void LimitMovement() {
        if (y <= 0) {
            y = 0;
        }

        if (y + height >= GetScreenHeight()) {
            y = GetScreenHeight() - height;
        }
    }

public:
    float x, y;
    float width, height;
    float speed;

    void Draw() {
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, RAYWHITE);
    }

    void Update() {
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
            y -= speed;
        }
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
            y += speed;
        }

        LimitMovement();
    }
};

class CpuPaddle : public Paddle {
public:
    void Update(const int ball_y, int ball_x, int ball_speed) {
        if (y + height / 2 > ball_y && ball_x <= GetScreenWidth() / 2 && ball_speed <= 0) {
            y -= speed;
        }

        if (y + height / 2 <= ball_y && ball_x <= GetScreenWidth() / 2 && ball_speed <= 0) {
            y += speed;
        }

        LimitMovement();
    }
};

Ball ball;
Paddle player;
CpuPaddle cpu;

int main() {
    constexpr int width = 1200;
    constexpr int height = 720;

    InitWindow(width, height, "Pong Game");
    SetTargetFPS(60);

    ball.radius = 20;
    ball.x = width / 2;
    ball.y = height / 2;
    ball.speed_x = 7;
    ball.speed_y = 7;

    player.width = 25;
    player.height = 120;
    player.x = width - player.width - 10;
    player.y = height / 2 - player.height / 2;
    player.speed = 6;

    cpu.height = 120;
    cpu.width = 25;
    cpu.x = 10;
    cpu.y = height / 2 - cpu.height / 2;
    cpu.speed = 6;

    while (!WindowShouldClose()) {
        //Update

        ball.Update();
        player.Update();
        cpu.Update(ball.y, ball.x, ball.speed_x);

        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{
                                        player.x, player.y, player.width, player.height
                                    })) {
            ball.speed_x *= -1;
        }

        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius,
                                    Rectangle{
                                        cpu.x, cpu.y, cpu.width, cpu.height
                                    })) {
            ball.speed_x *= -1;
        }

        // Draw
        BeginDrawing();
        //Background Color
        ClearBackground(Dark_Green);

        // Half to the right background color
        DrawRectangle(width / 2, 0, width / 2, height, Green);

        // Sides divider
        DrawLine(width / 2, 0, width / 2, height, RAYWHITE);
        // Circle for ball starting point
        DrawCircle(width / 2, height / 2, 100, Opaque_White);

        ball.Draw();
        player.Draw();
        cpu.Draw();

        DrawText(TextFormat("%i", cpu_score), width / 4 - 20, 20, 80,RAYWHITE);
        DrawText(TextFormat("%i", player_score), 3 * width / 4 - 20, 20, 80,RAYWHITE);

        // End of Drawing
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
