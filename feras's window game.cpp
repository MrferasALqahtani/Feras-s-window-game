#include "raylib.h"

static void Retry(Vector2& playerpos, Vector2 startpos, bool& finish , bool& won){
    playerpos = startpos;
    finish = 0;
    won = 0;
}

int main() {
    InitWindow(1200, 1200, "feras's window");
    SetTargetFPS(120);
    

    // circle
    const Vector2 startpos = {400.0f , 400.0f};
    Vector2 Pc = startpos;
    float Rc = 25.0f;
    float velocity = 500.0f;
    // rectangle (will be stationary for now)
    Vector2 Pr = {600.0f , 600.0f};
    Vector2 SZr = {100.0f , 100.0f};
    Rectangle goal = {Pr.x , Pr.y , SZr.x , SZr.y}; // the first 2 values are (x,y) and then length and width
    
    bool won = 0;
    bool finish = 0;
    int times = 0;
 
    while(!WindowShouldClose()){
        // delta time
        float dt = GetFrameTime();
        // key-binds (circle moving)
        if(!finish){
            if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) Pc.x += velocity * dt;
            if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) Pc.x -= velocity * dt;
            if(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) Pc.y += velocity * dt; // +y is down
            if(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) Pc.y -= velocity * dt; // -y is up

            if(CheckCollisionCircleRec(Pc , Rc , goal)){
                finish = 1;
                won = (GetRandomValue(0,1) == 1);
                times ++;
            }
        } else {
                if(IsKeyPressed(KEY_R)){
                    Retry(Pc , startpos, finish, won);
                }
                    
            }
        

        BeginDrawing(); // begin

        ClearBackground(DARKGRAY);

        DrawCircleV(Pc , Rc , VIOLET);
        // objective for the player
        DrawText("Go to the green square to win or fail !! (gamble w yo life)", 20 ,20 ,20, RAYWHITE);
        DrawText(TextFormat("Tries: %d", times), 20,50,22, BLUE);

        DrawRectangleV(Pr , SZr , GREEN);

        if(finish){
            (won ? DrawText("YOU WON !", 20, 80 , 24, GREEN) : DrawText("YOU LOST, TRY AGAIN", 20, 80 , 24, RED));
            DrawText("Press (R) to retry" , 20 , 112 , 20 ,WHITE);
        }

        EndDrawing(); // end
    }
    return 0;
}