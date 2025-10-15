#include "character.h"
#include "raymath.h"

Character::Character(int winWidth,int winHeight){
    width = texture.width / maxFrames;
    height = texture.height;

    screenPos = {static_cast<float>(winWidth) / 2.0f - scale * (0.5f * width),
                  static_cast<float>(winHeight)/2.0f - scale* (0.5f * height)};

}



void Character::tick(float deltaTime)
{
    BaseCharacter::tick(deltaTime) ;
    Vector2 direction{};
    // CORRECTED: Standard input directions
    if (IsKeyDown(KEY_A))
        direction.x -= 1.0; // Left
    if (IsKeyDown(KEY_D))
        direction.x += 1.0; // Right
    if (IsKeyDown(KEY_W))
        direction.y -= 1.0; // Up
    if (IsKeyDown(KEY_S))
        direction.y += 1.0; // Down

    if (Vector2Length(direction) != 0.0)
    {
        // CORRECTED: Use Vector2Add for movement
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed*deltaTime));

        // This part for flipping the sprite is now also more intuitive
        if (direction.x < 0.f)
            rightleft = -1.f; // Facing left
        if (direction.x > 0.f)
            rightleft = 1.f; // Facing right

        texture = run;
    }
    else
    {
        texture = idle;
    }

    

}