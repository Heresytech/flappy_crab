#include "Sprite.h"

class Obstacle
{
    public:
        Obstacle(Texture *texture, float length1);
        void draw(int projLoc, int modelLoc); //ф - ция прорисовки спрайта(в главном цикле) аргументы(адрес матрицы проекцииб адрес матрицы модели)
        void setPos(glm::vec2 pos); //ф - ция установки координат объекта
        void move(glm::vec2 pos, float delta_time, float speed); //ф - ция передвижения
        bool aabb_collide(Sprite spr);
};