/*
cmake -B build
cmake --build build --config Release 
build\Release\AP_1945.exe
*/
#include <raylib.h>
#include "aiv_vector.h"
#include <math.h>
#include <stdio.h>

#define TFPS 30
#define WW 640
#define WH 480
//sizes -2 e origin-1 rectangle per qualche motivo funziona
#define S1 30
#define S2 63
#define S3 30
#define SPE 4

#define ANSP 0.2

#define BP 100
#define ATS 0.2
#define BS 8
int bnext = 0;
void NextBullet(aiv_vector_t *bullets, bool *active, int x , int y)
{
    for (int i = 0; i < BP; i++)
    {
        if (!active[i] && i >= bnext-1)
        {
            Vector2 *b = aiv_vector_at(bullets,i);
            *b = (Vector2){x,y};
            active[i] = true;
            return;
        }
    }
    if (bnext >= BP){bnext = 0;}
    active[bnext] = false;
    bnext++;
    NextBullet(bullets,active,x,y);
}

int main ()
{
    
    //INITIALIZE STUFF
    InitWindow(WW,WH, "1945_AP");
    SetTargetFPS(TFPS);
    Texture2D atlas = LoadTexture("assets/atlas.png");
    SetTextureFilter(atlas, TEXTURE_FILTER_POINT);

    Rectangle waterRect =  {267,367,S1,S1};
    int scrolly = 0;

    Rectangle playerRect = {3,400,S2,S2};
    Vector2 moveTo = {0,0};
    Vector2 playerPos = {WW*0.5,WH*0.5};
    int playerSpeed = SPE;
    int currentSpeed = playerSpeed;
    char playerAnimationFrame = 0;

    aiv_vector_t bullets;
    aiv_vector_init(&bullets,sizeof(Vector2));
    float ats = 0.2;
    float atc = 0.0;
    Rectangle bulletRect = {168,235,S3,S3};
    //int bnext = 0;
    bool bActive[BP] = {false};
    for (int i = 0; i < BP; i++)
    {
        aiv_vector_add(&bullets,&(Vector2){0,0});
    }

    float deltaTemp = 0.0f;
    float animation = 0.0f;

    //UPDATE
    while (!WindowShouldClose())
    {
        
        BeginDrawing();
        ClearBackground(BLUE);

        //DRAW SCROLLING BACKGROUND (WATER,ISLANDS)
        for (int y = -S1; y < WH; y += S1)
        {
            for (int x = 0; x < WW; x += S1)
            {
                DrawTexturePro(atlas,waterRect,(Rectangle){x,y+scrolly,S1,S1},(Vector2){0,0},0,WHITE);            
            }           
        }
        
        //PLAYER
        playerRect.x = 3 + (playerAnimationFrame * (S2 +3));
        DrawTexturePro(atlas,playerRect,(Rectangle){playerPos.x,playerPos.y,S2,S2},(Vector2){0,0},0,WHITE);
        moveTo = (Vector2){0,0};
        if (IsKeyDown(KEY_RIGHT)){moveTo.x+=1;}
        if (IsKeyDown(KEY_LEFT)){moveTo.x-=1;}
        if (IsKeyDown(KEY_UP)){moveTo.y-=1;}
        if (IsKeyDown(KEY_DOWN)){moveTo.y+=1;}
        
        //PLAYER BULLETS
        if (IsKeyDown(KEY_SPACE) && atc >= ats)
        {
            NextBullet(&bullets, bActive,playerPos.x + S2/3, playerPos.y - 5);
            NextBullet(&bullets, bActive,playerPos.x + (S2/3) * 2, playerPos.y - 5);
            atc = 0;
            // Vector2 b1 = {playerPos.x + S2/3, playerPos.y - 5};
            // aiv_vector_add(&bullets,&b1);
            // Vector2 b2 = {playerPos.x + (S2/3) * 2, playerPos.y - 5};
            // aiv_vector_add(&bullets,&b2);
            // atc = 0;
            // printf("SHOOTING BULLET");
        }
        for (size_t i = 0; i < bullets.count; i++)
        {
            if (!bActive[i]) {continue;}
            Vector2 *b = aiv_vector_at(&bullets,i);
            DrawTexturePro(atlas,bulletRect,(Rectangle){b->x,b->y,S3,S3},(Vector2){S3*0.5,S3*0.5},90,WHITE);         
        }
        //DrawTexturePro(atlas,bulletRect,(Rectangle));

        //INT FIXED TIME UPDATES
        deltaTemp += GetFrameTime();
        animation += GetFrameTime();
        atc += GetFrameTime();
        while (deltaTemp >= 1.0f / TFPS ) 
        {
            deltaTemp -= 1.0f / TFPS;

            //BACKGROUND Y SCROLLING
            scrolly += 1;
            if (scrolly>S1){scrolly = 0;}     
            
            currentSpeed = playerSpeed + (int)roundf(playerSpeed/4);
            //MOVEMENTS
            if (moveTo.x != 0 && moveTo.y != 0)
            {
                currentSpeed = playerSpeed - (int)roundf(playerSpeed /4);
            }
            //moveTo = (Vector2){moveTo.x * currentSpeed,moveTo.y * currentSpeed};
            playerPos = (Vector2){playerPos.x + (moveTo.x * currentSpeed),playerPos.y + (moveTo.y* currentSpeed)};
            if (playerPos.x > WW - S2) {playerPos.x = WW -S2;}
            if (playerPos.x < 0) {playerPos.x = 0;}
            if (playerPos.y < 0) {playerPos.y = 0;}
            if (playerPos.y > WH - S2) {playerPos.y = WH -S2;}

            //BULLETs
            for (size_t i = 0; i < bullets.count; i++)
            {
                if (!bActive[i]){continue;}
                Vector2 *b = aiv_vector_at(&bullets,i);
                b->y -= BS;
                if (b->y < -S3) bActive[i] = false;
            }
            //ANIMATION
            if (animation > ANSP)
            {
                animation = 0;
                playerAnimationFrame += 1;
                if (playerAnimationFrame >= 3){playerAnimationFrame = 0;}
                
            }
        }
        //DrawText("HELLOWORLD",30,30,20,GREEN);
        EndDrawing();
    }
    aiv_vector_destroy(&bullets);
    UnloadTexture(atlas);
    CloseWindow();
    return 0;

}