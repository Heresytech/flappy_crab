#include "Obstacle.h"

Obstacle::Obstacle(Texture *texture, float height1, float gap,  glm::mat4 proj) 
{
    column1 = {texture, 128.0f, height1, proj};
    column2 = {texture, 128.0f, 800.0f - height1 - gap, proj};
    Height1 = height1;
};

void Obstacle::draw(int projLoc, int modelLoc)
{
    column1.draw(projLoc, modelLoc);
    column2.draw(projLoc, modelLoc);
}

void Obstacle::setPos_Bottom_Top()
{
    column1.position = {800.0f - 128.0f, Height1 / 2};
    column2.position = {800.0f - 128.0f, 800.0f - column2.Height};
}

void Obstacle::move(glm::vec2 pos, float delta_time, float speed)
{
    column1.move(pos, delta_time, speed);
    column2.move(pos, delta_time, speed);
}

bool Obstacle::aabb_collide(Sprite &spr)
{
    if(column1.aabb_collide(spr) || column2.aabb_collide(spr))
    {
        return true;
    }
    return false;
}