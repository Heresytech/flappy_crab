#include <iostream>
#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <cmath>
#include "stb_image.h"
#include "shaderClass.h"
#include "VAO.h"
#include "Sprite.h"
#include "VBO.h"
#include "Obstacle.h"
#include "EBO.h"
#include "Texture.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <cstdlib>
#include <vector>
#include <ctime>
#include <string>
glm::vec2 playerPos = glm::vec2(400.0f, 300.0f);

// Vertices(player and stuff) coordinates
GLfloat vertices[] =
    {
        //     COORDINATES     /        COLORS      /   TexCoord  //
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // Lower left corner
        -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,  // Upper left corner
        0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // Upper right corner
        0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f   // Lower right corner
};

// Indices for vertices(player and stuff) order
GLuint indices[] =
    {
        0, 2, 1, // Upper triangle
        0, 3, 2  // Lower triangle
};

using namespace std;
int main()
{
    bool cooked = false;
    bool dodged = false;
    int score = 0;              // сколько колонок прошли
    float playerSpeed = 300.0f; // Скорость в пикселях в секунду
    float deltaTime = 0.0f;
    float lastFrame = 0.0f;
    float velocityY = 0.0f;            // Текущая вертикальная скорость
    const float jumpImpulse = -300.0f; // Сила мгновенного рывка вверх (пикс/с)
    const float gravity = 900.0f;      // Постоянная гравитация вниз (пикс/с²)
    const float maxFallSpeed = 600.0f; // Максимальная скорость падения

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // инициализация GLFW
    glfwInit();

    // говорим GLFW, какую версию GLFW мы используем
    // в этом случае мы используем OPENGl 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // говорим либе, что используем CORE profile
    // это значит, что мы используем современные ф-ции
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // окно не изменить
    // создаем окно GLFW 800x800 пикселей
    GLFWwindow *window = glfwCreateWindow(800, 800, "flappy_crab", NULL, NULL);
    // проверка на ошибки в создании окна
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    // загружаем окно в контекст
    glfwMakeContextCurrent(window);

    // загружаем GLAD, конфигурирующую OpenGL
    gladLoadGL();
    // указываем вид камеры
    // в это случае координаты камеры x = 0, y = 0, to x = 800, y = 800
    glViewport(0, 0, 800, 800);

    // класс шейдерной программы
    Shader shaderProgram("Shaders/default.vert", "Shaders/default.frag");

    // генерация объекта вершинного массива
    VAO VAO1;
    VAO1.Bind();

    //  генерация объекта вершинного буфера и соединение его с вершинами
    VBO VBO1(vertices, sizeof(vertices));
    // генерация объекта буфера элементов и соединение его с масивом индексов
    EBO EBO1(indices, sizeof(indices));

    VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8 * sizeof(float), (void *)0);
    VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8 * sizeof(float), (void *)(3 * sizeof(float)));
    VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8 * sizeof(float), (void *)(6 * sizeof(float)));

    // отвязка объектов
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    // Настраиваем ортографическую камеру (800x800)
    float scrWidth = 800.0f;
    float scrHeight = 800.0f;
    glm::mat4 projection = glm::ortho(0.0f, scrWidth, scrHeight, 0.0f, -1.0f, 1.0f);

    // Текстура краба
    Texture crab("Textures/crabik/crabik_red.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    crab.texUnit(shaderProgram, "tex0", 0);

    // Текстура сетки рыбаков
    Texture column("Textures/setka/setka3.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    column.texUnit(shaderProgram, "tex0", 0);

    Sprite player1(&crab, 64.0f, 64.0f, projection); // спрайт игрока
    player1.setPos(playerPos);

    Obstacle obst1(&column, 300.0f, 150.0f, projection); // класс препятствия
    obst1.setPos_Bottom_Top();
    shaderProgram.Activate();

    // Получаем локации uniform-переменных до цикла
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "uModel");
    int projLoc = glGetUniformLocation(shaderProgram.ID, "uProjection");

    // Main while loop
    // Включаем смешивание цветов (достаточно вызвать один раз при инициализации)
    glEnable(GL_BLEND);
    // Устанавливаем стандартную формулу прозрачности
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    bool isPaused = true;           // Игра начинается на паузе
    bool wPressedLastFrame = false; // Была ли нажата W в прошлом кадре
    bool enterPressedLastFrame = false;
    glfwSetWindowTitle(window, "flappy_crab - Press W to Start");
    while (!glfwWindowShouldClose(window))
    {
        // 1. Расчет времени
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // 2. Отслеживаем нажатия клавиш W и Enter
        bool wPressedNow = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
        bool wJustPressed = (wPressedNow && !wPressedLastFrame);
        wPressedLastFrame = wPressedNow;

        bool enterPressedNow = (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS);
        bool enterJustPressed = (enterPressedNow && !enterPressedLastFrame);
        enterPressedLastFrame = enterPressedNow;

        // Если игра на паузе — ждём нажатия Enter для старта
        if (isPaused)
        {
            if (cooked)
            {
                glfwSetWindowTitle(window, ("part of the team, part of the soup! Press Enter to beat ur previous score: " + to_string(score)).c_str());
            }
            else
            {
                glfwSetWindowTitle(window, "flappy_crab - Press Enter to Start");
            }

            // Запускаем игру только при нажатии Enter
            if (enterJustPressed)
            {
                // Респавн игрока и препятствия при старте
                playerPos = glm::vec2(400.0f, 300.0f);
                obst1 = {&column, static_cast<float>(200 + (std::rand() % 201)), 150.0f, projection};
                obst1.setPos_Bottom_Top();

                score = 0;
                dodged = false;
                cooked = false;
                isPaused = false;
                velocityY = jumpImpulse; // Первый рывок вверх при старте
                glfwSetWindowTitle(window, "flappy_crab");
            }
        }
        else // Игра запущена — работает обычная физика
        {
            if (wJustPressed)
            {
                velocityY = jumpImpulse;
            }

            velocityY += gravity * deltaTime;
            if (velocityY > maxFallSpeed)
                velocityY = maxFallSpeed;

            playerPos.y += velocityY * deltaTime;
            player1.setPos(playerPos);

            // Движение препятствий и проверка столкновений
            obst1.move({-1.0f, 0.0f}, deltaTime, 100.0f);

            // Проверка столкновений с колонной и границами экрана (с учётом половины высоты краба 32.0f)
            if (obst1.aabb_collide(player1) || playerPos.y - 32.0f < 0.0f || playerPos.y + 32.0f > 800.0f)
            {
                isPaused = true;
                cooked = true;
            }

            // Проверка прохождения колонны
            if (!dodged && obst1.column1.position.x + obst1.column1.Width < playerPos.x - 32.0f)
            {
                dodged = true;
                score++;
            }

            // Спавн новой колонки
            if (obst1.column1.position.x < -obst1.column1.Width)
            {
                obst1 = {&column, static_cast<float>(200 + (std::rand() % 201)), 150.0f, projection};
                obst1.setPos_Bottom_Top();
                dodged = false;
            }

            glfwSetWindowTitle(window, ("flappy_crab[SCORE]: " + to_string(score)).c_str());
        }
        // 3. Отрисовка сцены
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shaderProgram.Activate();
        VAO1.Bind();

        player1.draw(projLoc, modelLoc);
        obst1.draw(projLoc, modelLoc);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    column.Delete();
    crab.Delete();
    shaderProgram.Delete();

    glfwDestroyWindow(window);

    glfwTerminate();
    return 0;
}
