#include <raylib.h>
/*
cmake -B build
cmake --build build --config Release 
*/
int main ()
{
    InitWindow(640,480, "1945_AP");
    SetTargetFPS(30);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLUE);
        DrawText("HELLOWORLD",30,30,20,GREEN);
        EndDrawing();
    }
    CloseWindow();
    return 0;

}