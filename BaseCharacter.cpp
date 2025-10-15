#include "BaseCharacter.h"

BaseCharacter::BaseCharacter(){

}

void BaseCharacter::undoMovement(){
    worldPos = worldPosLastFrame;
}
Rectangle BaseCharacter::getCollsionRec(){
    return Rectangle{
        screenPos.x,
        screenPos.y,
        width*scale,
        height*scale
    };
}
void BaseCharacter::tick(float deltaTime){
      worldPosLastFrame = worldPos; 
      // update animation frame
    runningTime += deltaTime;
    if (runningTime >= updateTime)
    {
        frame++;
        runningTime = 0.f;
        if (frame > maxFrames)
            frame = 0;
    }
    // draw the character
   // draw the character
    Rectangle source{
          frame * width,              // ✓ Correct: use full frame width
          0.0f, 
          rightleft * width,          // ✓ Correct: use full frame width
         (float)height};

    Rectangle dest{
         screenPos.x, 
         screenPos.y, 
         scale * width,              // ✓ Correct: scale the full frame width
         scale * (float)height
    };
    DrawTexturePro(texture, source, dest, Vector2{}, 0.f, WHITE);
}