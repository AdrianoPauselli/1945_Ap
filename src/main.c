/*
cmake -B build
cmake --build build --config Release 
build\Release\AP_1945.exe

cmake --build build --config Release && build\Release\AP_1945.exe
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
#define S4 48
#define SPE 4
#define ANF 3
#define ANSP 0.2

#define BP 100
#define ATS 0.2
#define BS 8
#define EBS 4
int bnext = 0;
int ebnext = 0;


#define NE 7                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
#define ME 10 //MAXENEMIES
#define fiorellinox 0.04
#define enemyLife 15

bool Colliding(Rectangle a, Rectangle b)
{
    if (a.x<b.x+b.width&&a.x+a.width>b.x&&a.y<b.y+b.height&&a.y+a.height>b.y){return true;}
    return false;
    // if ((a.x >= b.x && a.x <= b.x+b.width) && (a.y >=)
    
}

void NextBullet(aiv_vector_t *bullets, bool enemybullet, bool *active, int x , int y)
{
    int *next = enemybullet ? &ebnext : &bnext;
    for (int i = 0; i < BP; i++)
    {
        if (!active[i] && i >= *next-1)
        {
            Vector2 *b = aiv_vector_at(bullets,i);
            *b = (Vector2){x,y};
            active[i] = true;
            return;
        }
    }
    
    if (*next >= BP){*next = 0;}
    active[*next] = false;
    *next += 1;
    NextBullet(bullets,enemybullet,active,x,y);
}

int main ()
{
    
    
    //INITIALIZE STUFF
    InitWindow(WW,WH, "1945_AP");
    SetTargetFPS(TFPS);
    Texture2D atlas = LoadTexture("assets/atlas.png");
    SetTextureFilter(atlas, TEXTURE_FILTER_POINT);
    //backgroundstuff
    Rectangle waterRect =  {267,367,S1,S1};
    int scrolly = 0;
    //player
    Rectangle playerRect = {3,400,S2,S2};
    Vector2 moveTo = {0,0};
    Vector2 playerPos = {WW*0.5,WH*0.5};
    int playerSpeed = SPE;
    int currentSpeed = playerSpeed;
    char playerAnimationFrame = 0;
    int pLife = 3;




    //ENEMYbullets
    aiv_vector_t eBullets;
    aiv_vector_init(&eBullets,sizeof(Vector2));
    float eAts = 3.0f;
    float eAtc [ME];
    for (int i = 0; i< ME;i++)
    {
        float floatTemp = eAts / (float)ME;
        eAtc[i] = floatTemp * i;        
    }
    Rectangle eBulletRect = {266,105,S3,S3};
    bool ebActive[BP] = {false};
   

    //bullets
    aiv_vector_t bullets;
    aiv_vector_init(&bullets,sizeof(Vector2));
    float ats = 0.2;
    float atc = 0.0;
    Rectangle bulletRect = {168,235,S3,S3};
    bool bActive[BP] = {false};


    //enemies
    aiv_vector_t enemies;
    aiv_vector_init(&enemies, sizeof(Vector2));
    Rectangle enemyRect = {3,467,S1,S1+1};
    float eNext= NE;
    float esc = 6.0f;
    int esp = SPE;
    esp = 1;
    Vector2 emt = {0,0};
    float exc = 0;
    bool exb = true;
    Vector2 enemyMoveTo [ME]= {0};
    int eLife [ME];


    for (int i = 0; i< ME; i++)
    {
        eLife[i] =  enemyLife;
    }
    float fiorellino [ME]= {0.0f};

    //int bnext = 0;
    // printf(eLife);

    for (int i = 0; i < ME; i++)
    {
        printf("%d",eLife[i]);      
    }

    for (int i = 0; i < BP; i++)
    {
        aiv_vector_add(&bullets,&(Vector2){0,0});
        aiv_vector_add(&eBullets,&(Vector2){0,0});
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
            NextBullet(&bullets,false, bActive,playerPos.x + S2/3, playerPos.y - 5);
            NextBullet(&bullets,false, bActive,playerPos.x + (S2/3) * 2, playerPos.y - 5);
            atc = 0;
            // Vector2 b1 = {playerPos.x + S2/3, playerPos.y - 5};
            // aiv_vector_add(&bullets,&b1);
            // Vector2 b2 = {playerPos.x + (S2/3) * 2, playerPos.y - 5};
            // aiv_vector_add(&bullets,&b2);
            // atc = 0; 
            // printf("SHOOTING BULLET");
        }
        //ENEMY BULLETS
        // if (IsKeyDown(KEY_F) && eAtc >= eAts)
        // {
        //     NextBullet(&eBullets, true,ebActive, playerPos.x + S2/3, playerPos.y - 5);
        //     NextBullet(&eBullets, true,ebActive,playerPos.x + (S2/3) * 2, playerPos.y - 5);
        //     eAtc = 0;
        //     // Vector2 b1 = {playerPos.x + S2/3, playerPos.y - 5};
        //     // aiv_vector_add(&bullets,&b1);
        //     // Vector2 b2 = {playerPos.x + (S2/3) * 2, playerPos.y - 5};
        //     // aiv_vector_add(&bullets,&b2);
        //     // atc = 0;
        //     // printf("SHOOTING BULLET");
        // }
        for (size_t i = 0; i < BP; i++)
        {
            if (bActive[i])// {continue;}
            {
                Vector2 *b = aiv_vector_at(&bullets,i);
                DrawTexturePro(atlas,bulletRect,(Rectangle){b->x,b->y,S3,S3},(Vector2){S3*0.5,S3*0.5},90,WHITE);
            }
            if (ebActive[i])
            {
                Vector2 *b = aiv_vector_at(&eBullets,i);
                DrawTexturePro(atlas,eBulletRect,(Rectangle){b->x,b->y,S3,S3},(Vector2){S3*0.5,S3*0.5},90,WHITE);
            }
            // for (size_t i = 0; i < enemies.count;i++)
            // {
            //     if (Colliding())
            // }         
        }
        
        //DrawTexturePro(atlas,bulletRect,(Rectangle));
        
        //ENEMY
        enemyRect.x = 3 + (playerAnimationFrame * (S1 +3));
        for (size_t i = 0; i < enemies.count; i++)
        {
            Vector2 *e = aiv_vector_at(&enemies,i);
            
            if (fiorellino[i] >= 0.0f){DrawTexturePro(atlas,enemyRect,(Rectangle){e->x,e->y,S2,S2},(Vector2){0,0},0,RED); fiorellino[i]-=GetFrameTime();}
            else {DrawTexturePro(atlas,enemyRect,(Rectangle){e->x,e->y,S2,S2},(Vector2){0,0},0,WHITE);}
             //ENEMY BULLETS
            if (eAtc[i] >= eAts)
            {
                eAtc[i] = 0;
                NextBullet(&eBullets, true,ebActive, e->x + (S2 * 0.5) , e-> y + S2 +5);
                Vector2 b1 = {e->x , e-> y + S2 +5};
                // aiv_vector_add(&bullets,&b1);
                // atc = 0;
                printf("SHOOTING BULLET");
            }


        }
      

        //--------------------------------------------------------------------------------------------------------------------------------------------------------
        //INT FIXED TIME UPDATES
        deltaTemp += GetFrameTime();
        animation += GetFrameTime();
        atc += GetFrameTime();
        esc += GetFrameTime();
        exc += GetFrameTime();
        for (int i = 0; i < ME; i++)
        {
            eAtc[i] += GetFrameTime();
        }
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
                for (size_t ii = 0; ii < enemies.count; ii++)
                {
                    Vector2 *e = aiv_vector_at(&enemies,ii);
                    Rectangle bulletHitBox = (Rectangle){b->x - S3 * 0.2,b->y - S3 * 0.5,S3 * 0.2,S3};
                    //DrawRectangleLinesEx((Rectangle){b->x - S3 * 0.2,b->y - S3 * 0.2,S3 * 0.2,S3},2,RED);
                    // DrawRectangleLinesEx((Rectangle){e->x,e->y,S2,S2},2,BLUE);
                    if (Colliding(bulletHitBox,(Rectangle){e->x,e->y,S2,S2}))
                    {
                        eLife[ii]--;
                        bActive[i] = false;
                        fiorellino[ii] = fiorellinox;                                                                                   //fiorellino
                        if (eLife[ii]<=0){e->y = -200;eLife[ii]=enemyLife;}                        
                        //printf("AOOO");
                    }

                }
            }
            //ENEMYBULLETS
            for (size_t i = 0; i < eBullets.count; i++)
            {
                if (!ebActive[i]){continue;}
                Vector2 *b = aiv_vector_at(&eBullets,i);
                b->y += EBS;
                if (b->y > WH+S3) ebActive[i] = false;
                // for (size_t ii = 0; ii < enemies.count; ii++)
                // {
                //     Vector2 *e = aiv_vector_at(&enemies,ii);
                //     Rectangle bulletHitBox = (Rectangle){b->x - S3 * 0.2,b->y - S3 * 0.5,S3 * 0.2,S3};
                //     //DrawRectangleLinesEx((Rectangle){b->x - S3 * 0.2,b->y - S3 * 0.2,S3 * 0.2,S3},2,RED);
                //     // DrawRectangleLinesEx((Rectangle){e->x,e->y,S2,S2},2,BLUE);
                //     if (Colliding(bulletHitBox,(Rectangle){e->x,e->y,S2,S2}))
                //     {
                //         eLife[ii]--;
                //         bActive[i] = false;
                //         fiorellino[ii] = fiorellinox;                                                                                   //fiorellino
                //         if (eLife[ii]<=0){e->y = -200;eLife[ii]=enemyLife;}                        
                //         //printf("AOOO");
                //     }

                // }
                //Vector2 *e = aiv_vector_at(&player,ii);
                Rectangle bulletHitBox = (Rectangle){b->x +4  - S3 * 0.3,b->y - S3 * 0.3,S3 * 0.3,S3 * 0.3};
                DrawRectangleLinesEx(bulletHitBox,2,RED);
                    // DrawRectangleLinesEx((Rectangle){e->x,e->y,S2,S2},2,BLUE);
                if (Colliding(bulletHitBox,(Rectangle){playerPos.x,playerPos.y,S2,S2}))
                    {
                        pLife--;
                        ebActive[i] = false;
                        //fiorellino[ii] = fiorellinox;                                                                                   //fiorellino
                        //if (eLife[ii]<=0){e->y = -200;eLife[ii]=enemyLife;}  
                        if (pLife <= 0){printf("GAMEOVER");}                      
                        //printf("AOOO");
                    }

            }

            

            //ENEMY
            if (exc > 0.4)
            {
                exc = 0;
                exb = true;
            }
            if (esc >= eNext && enemies.count < ME)
            {
                esc = 0;
                Vector2 e = {GetRandomValue(0,WW -S2), -S2};perror;
                aiv_vector_add(&enemies, &e);
            }

            for (int i = (int)enemies.count -1; i >= 0; i--)
            {
                Vector2 *e = aiv_vector_at(&enemies, i);
                if (exb == true)
                {
                    enemyMoveTo[i] = (Vector2){GetRandomValue(-2,2), esp};
                }

                // emt = (Vector2){emt.x, esp};
                e->x += enemyMoveTo[i].x;
                e->y += enemyMoveTo[i].y;
                if (e-> x < 0){e->x = 0;}
                if (e-> x > WW - S2){e->x = WW - S2;}
                if (e->y > WH){e->y = -S2;}
            }
            exb = false;

            

            //ANIMATION
            if (animation > ANSP)
            {
                animation = 0;
                playerAnimationFrame += 1;
                if (playerAnimationFrame >= ANF){playerAnimationFrame = 0;}               
            }
        }
        //DrawText("HELLOWORLD",30,30,20,GREEN);
        EndDrawing();
    }
    aiv_vector_destroy(&bullets);
    aiv_vector_destroy(&eBullets);
    aiv_vector_destroy(&enemies);
    UnloadTexture(atlas);
    CloseWindow();
    return 0;
    

}



void whilee()
{
    MemAlloc(sizeof(Vector2));
    while (true)
    {
        while(true)
        {
            whilee();
            printf("ramranch1");
        }
    }
}

