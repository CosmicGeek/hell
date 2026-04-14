#include<raylib.h>
#include<stdlib.h>
#include<math.h>

const int screenWidth = 800;
const int screenHeight = 800;

struct ball{
    float ballPosX;
    float ballPosY;
    float Xvel;
    float Yvel;
};
struct ball ball = {400, 400, 5, 5};          

struct enemy
{
    float enemyPosX;
    float enemyPosY;
};
struct enemy enemyno[100]; 

void spawnEnemy(struct enemy *e) {
    int side = rand() % 4; // 0: left, 1: right, 2: top, 3: bottom
    switch(side) {
        case 0: // left
            e->enemyPosX = -16;
            e->enemyPosY = rand() % screenHeight;
            break;
        case 1: // right
            e->enemyPosX = screenWidth + 16;
            e->enemyPosY = rand() % screenHeight;
            break;
        case 2: // top
            e->enemyPosX = rand() % screenWidth;
            e->enemyPosY = -16;
            break;
        case 3: // bottom
            e->enemyPosX = rand() % screenWidth;
            e->enemyPosY = screenHeight + 16;
            break;
    }
}

void moveEnemies() {
    float speed = 2.0f;
    for(int i = 0; i < 5; i++) {
        float dx = ball.ballPosX - enemyno[i].enemyPosX;
        float dy = ball.ballPosY - enemyno[i].enemyPosY;
        float dist = sqrt(dx*dx + dy*dy);
        if(dist > 0) {
            enemyno[i].enemyPosX += (dx / dist) * speed;
            enemyno[i].enemyPosY += (dy / dist) * speed;
        }
    }
}

void movement()
{ 

    if (IsKeyDown(KEY_S))
    {
        ball.ballPosY += ball.Xvel;
    }

    if(IsKeyDown(KEY_W))
    {
        ball.ballPosY -= ball.Yvel;       
    }
        
    if(IsKeyDown(KEY_A))
    {
        ball.ballPosX -= ball.Xvel;
    }

    if(IsKeyDown(KEY_D))
    {
        ball.ballPosX += ball.Xvel;
    }

}
void broders()
{
            if (ball.ballPosX > screenWidth - 16)
        {
            ball.ballPosX = screenWidth - 16;
        }
        if (ball.ballPosY > screenHeight - 16)
        {
            ball.ballPosY = screenHeight - 16;
        }
        if (ball.ballPosX < 16)
        {
            ball.ballPosX = 16;
        }
        if (ball.ballPosY < 16)
        {
            ball.ballPosY = 16;
        }

}


int main(void)
{  
    
    InitWindow(screenWidth, screenHeight, "Ligma");
    SetTargetFPS(60);

    // Spawn enemies outside the screen
    for(int i = 0; i < 5; i++) {
        spawnEnemy(&enemyno[i]);
    }


    while (!WindowShouldClose())
    {

        movement();
        broders();
        moveEnemies();

        // Remove the old enemy spawning code
        // enemyno[0].enemyPosX = rand() % screenWidth;
        // enemyno[0].enemyPosY = rand() % screenHeight;

        BeginDrawing();
            ClearBackground(GRAY);
            DrawCircle(ball.ballPosX,ball.ballPosY,16,RED);
            // Draw all enemies
            for(int i = 0; i < 5; i++) {
                DrawCircle(enemyno[i].enemyPosX, enemyno[i].enemyPosY, 16, BLUE);
            }
        EndDrawing();


    }
    CloseWindow();
    return 0;
}