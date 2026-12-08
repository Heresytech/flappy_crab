#include <iostream>
#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <cmath>
#include "stb_image.h"
#include "shaderClass.h"
#include "VAO.h"
#include "Sprite.h"
#include "VBO.h"
#include "EBO.h"
#include "Texture.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

glm::vec2 playerPos = glm::vec2(400.0f, 300.0f);

float playerSpeed = 300.0f; // Скорость в пикселях в секунду

float deltaTime = 0.0f;
float lastFrame = 0.0f;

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

    float velocityY = 0.0f;            // Текущая вертикальная скорость
    const float jumpImpulse = -400.0f; // Сила мгновенного рывка вверх (пикс/с)
    const float gravity = 900.0f;     // Постоянная гравитация вниз (пикс/с²)
    const float maxFallSpeed = 600.0f; // Максимальная скорость падения

  
   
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

    Sprite player1(&crab, 64.0f, 64.0f, projection);      // спрайт игрока
    Sprite obstacle(&column, 128.0f, 256.0f, projection); // спрайт препятствия

    obstacle.setPos({400.0f, 400.0f});

    shaderProgram.Activate();

    // Получаем локации uniform-переменных до цикла
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "uModel");
    int projLoc = glGetUniformLocation(shaderProgram.ID, "uProjection");

    // Main while loop
    // Включаем смешивание цветов (достаточно вызвать один раз при инициализации)
    glEnable(GL_BLEND);
    // Устанавливаем стандартную формулу прозрачности
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    bool wPressedLastFrame = false; // Была ли нажата W в прошлом кадре

  
    
    while (!glfwWindowShouldClose(window))
    {
        // 1. Расчет времени
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

       //2. Ввод игрока
        bool wPressedNow = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);

        // Срабатывает ТОЛЬКО в момент нажатия 
        if (wPressedNow && !wPressedLastFrame)
        {
            velocityY = jumpImpulse; // Мгновенно задаем резкую скорость вверх
        }
        wPressedLastFrame = wPressedNow;

        // Гравитация действует на краба всегда (плавно гасит рывок и тянет вниз)
        velocityY += gravity * deltaTime;

        // Ограничиваем максимальную скорость падения
        if (velocityY > maxFallSpeed)
            velocityY = maxFallSpeed;

        // Двигаем игрока
        playerPos.y += velocityY * deltaTime;


        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        // Clean the back buffer and assign the new color to it
        glClear(GL_COLOR_BUFFER_BIT);

        shaderProgram.Activate();
        VAO1.Bind();

        cout << player1.aabb_collide(obstacle) << endl;

        player1.setPos(playerPos);
        // Рисуем первого краба
        player1.draw(projLoc, modelLoc);

        // obstacle.move({-1.0, 0.0}, deltaTime, 200.0f);
        obstacle.draw(projLoc, modelLoc);
        // player2.draw(projLoc, modelLoc);

        // crab.Unbind();

        // Swap the back buffer with the front buffer
        glfwSwapBuffers(window);
        // Take care of all GLFW events
        glfwPollEvents();

        // Specify the color of the background
    }

    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    column.Delete();
    crab.Delete();
    shaderProgram.Delete();
    // Delete window before ending the program
    glfwDestroyWindow(window);
    // Terminate GLFW before ending the program
    glfwTerminate();
    return 0;
}
