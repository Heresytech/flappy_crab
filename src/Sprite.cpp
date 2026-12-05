#include "Sprite.h"

// конструктор класса Sprite
Sprite::Sprite(Texture *texture, float width, float height, glm::mat4 proj) : tex(texture), Width(width), Height(height), projection(proj)
{
}

void Sprite::setPos(glm::vec2 pos)
{
    position = pos; // указываем конкрентную позицию
}

void Sprite::draw(int projLoc, int modelLoc)
{
    // Рисуем первого краба
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));
    model = glm::scale(model, glm::vec3(Width, Height, 1.0f));

    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    tex->Bind();

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}