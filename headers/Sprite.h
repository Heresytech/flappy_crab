#ifndef SPRITE_CLASS_H
#define SPRITE_CLASS_H

#include "GLFW/glfw3.h"
#include <cmath>
#include "stb_image.h"
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Texture.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Sprite
{
    public:
    float x, y;
       Sprite(Texture &texture, float width, float height);
       ~Sprite(); //деструктор класса для удаления текстуры из памяти
       void draw(); //ф - ция прорисовки спрайта(в главном цикле)
       void move(float x, float y);
};

#endif