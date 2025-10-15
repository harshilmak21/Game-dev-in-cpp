#include"raylib.h"
#include "BaseCharacter.h"


class Character : public BaseCharacter

{
public:
  
    virtual void tick(float deltaTime) override;
    Character(int windWidth,int winHeight);
   

    

private:
};
   