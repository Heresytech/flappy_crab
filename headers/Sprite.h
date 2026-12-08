#ifndef SPRITE_CLASS_H
#define SPRITE_CLASS_H


#include "Texture.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

class Sprite
{
    public:
    glm::vec2 position = glm::vec2(0.0f, 0.0f);
    Texture *tex;
    glm::mat4 projection;
    float Width, Height;
       Sprite();
       Sprite(Texture *texture, float width, float height, glm::mat4 proj);
       void draw(int projLoc, int modelLoc); //ф - ция прорисовки спрайта(в главном цикле) аргументы(адрес матрицы проекцииб адрес матрицы модели)
       void setPos(glm::vec2 pos); //ф - ция установки координат объекта
       void move(glm::vec2 pos, float delta_time, float speed); //ф - ция передвижения
       bool aabb_collide(Sprite &spr);
};

#endif