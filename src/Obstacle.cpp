#include "Obstacle.h"
#define WIDTH 100.f

Obstacle::Obstacle()
{

};
Obstacle::Obstacle(Texture *texture, float height1, float gap, glm::mat4 proj)
{
    if (height1 + gap < 800.0f && height1 > 0.0f && gap > 0.0f)
    {
        column1 = {texture, WIDTH, height1, proj};
        column2 = {texture, WIDTH, (800.0f - height1 - gap), proj};
        Gap = gap;
        Height1 = height1;
    }
    
};

void Obstacle::draw(int projLoc, int modelLoc)
{
    column1.draw(projLoc, modelLoc);
    column2.draw(projLoc, modelLoc);
}

//стартовая позиция препятствия
void Obstacle::setPos_Bottom_Top()
{
    column1.position = {(800.0f + WIDTH / 2), Height1 / 2};
    column2.position = {(800.0f + WIDTH / 2),  800.f - column2.Height / 2};
}

void Obstacle::move(glm::vec2 pos, float delta_time, float speed)
{
    column1.move(pos, delta_time, speed);
    column2.move(pos, delta_time, speed);
}

bool Obstacle::aabb_collide(Sprite &spr)
{
    if (column1.aabb_collide(spr) || column2.aabb_collide(spr))
    {
        return true;
    }
    return false;
}