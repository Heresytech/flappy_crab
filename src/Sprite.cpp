#include "Sprite.h"
#include <iostream>

Sprite::Sprite()
{
}

// конструктор класса Sprite
Sprite::Sprite(Texture *texture, float width, float height, glm::mat4 proj) : tex(texture), Width(width), Height(height), projection(proj)
{
}


void Sprite::setPos(glm::vec2 pos)
{
    position = pos; // указываем конкретную позицию
}

void Sprite::move(glm::vec2 direction, float delta_time, float speed)
{
    position += glm::normalize(direction) * delta_time * speed;
}

bool Sprite::aabb_collide(Sprite &spr2) 
{
    bool collisionX = std::abs(position.x - spr2.position.x) < (Width + spr2.Width) / 2.0f;
    bool collisionY = std::abs(position.y - spr2.position.y) < (Height + spr2.Height) / 2.0f;

    return collisionX && collisionY;
}

void Sprite::draw(int projLoc, int modelLoc)
{
    
    glm::mat4 model = glm::mat4(1.0f); //единичная матрица модели
    model = glm::translate(model, glm::vec3(position, 0.0f)); //передвигаем на позицию
    model = glm::scale(model, glm::vec3(Width, Height, 1.0f)); //масштабируем

    //матрицы отсылаются в шейдер
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection)); 
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    
    //прикрепляется текстура
    tex->Bind();
    
    //рисуется квадратик
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}