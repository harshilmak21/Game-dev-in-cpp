#include "raylib.h"
#include "raymath.h"
#include "character.h"
#include "Prop.h"
#include "Enemy.h"

int main()
{
    const int windowWidth{384};
    const int windowHeight{384};
    InitWindow(windowWidth, windowHeight, "final game");

    // --- FIX 1: Correctly load idle and run textures into separate variables ---
    Texture2D map = LoadTexture("C:/gamedev/finalgame/nature_tileset/OpenWorldMap24x24.png");
    Vector2 mapPos{0.0, 0.0};
    const float mapscale{4.0f};

    Character knight{windowWidth,windowHeight};

    Prop props[2]{
        Prop{Vector2{600.f,300.f},LoadTexture("C:/gamedev/finalgame/nature_tileset/Rock.png")},
        Prop{Vector2{400.f,50000.f},LoadTexture("C:/gamedev/finalgame/nature_tileset/Log.png")}
 
    };
    Enemy goblin{
        Vector2{},
        LoadTexture("C:/gamedev/finalgame/characters/goblin_idle_spritesheet.png"),
        LoadTexture("C:/gamedev/finalgame/characters/goblin_run_spritesheet.png")
     
    };
    
   

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        mapPos = Vector2Scale(knight.getworldPos(), -1.f);

        // draw the map
        DrawTextureEx(map, mapPos, 0.0, mapscale, WHITE);

        for(auto prop : props){
            prop.Render(knight.getworldPos());
        }

        // update and draw the knight
        knight.tick(GetFrameTime());
        if  (knight.getworldPos().x < 0.f || 
             knight.getworldPos().y < 0.f ||
             knight.getworldPos().x + windowWidth > map.width * mapscale ||
             knight.getworldPos().y + windowHeight > map.height * mapscale)
             {
                knight.undoMovement();
             }
             // check prop collisionss
    
             for(auto prop : props){
                if (CheckCollisionRecs(prop.getCollisionRec(knight.getworldPos()),knight.getCollsionRec()))
                {
                    knight.undoMovement();
                }
             }
        goblin.Tick();     


        EndDrawing();
    }
    CloseWindow();
}