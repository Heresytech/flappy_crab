#include "Sprite.h"

class Obstacle
{
    public:
        Sprite column1;
        Sprite column2;
        float Height1;
        float Gap;
        Obstacle();
        Obstacle(Texture *texture, float height1, float gap, glm::mat4 proj); //текстура, высота первого препятствия 
        void draw(int projLoc, int modelLoc); //ф - ция прорисовки спрайта(в главном цикле) аргументы(адрес матрицы проекцииб адрес матрицы модели)
        void setPos_Bottom_Top(); //ф - ция установки координат объекта
        void move(glm::vec2 pos, float delta_time, float speed); //ф - ция передвижения
        bool aabb_collide(Sprite &spr);
};