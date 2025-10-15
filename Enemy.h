
#include "raylib.h"
#include "raymath.h"
#include "BaseCharacter.h"

// Define the Enemy class
class Enemy
{
public:
    Enemy(Vector2 pos, Texture2D idle_texture, Texture2D run_texture);
    virtual void tick(float deltaTime);
    void undoMovement();
    Rectangle getCollisionRec();

private:
    
};

