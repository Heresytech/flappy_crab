#include <iostream>
#include <glad/glad.h>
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

glm::vec2 playerPos = glm::vec2(400.0f, 300.0f);
glm::vec2 playerPos2 = glm::vec2(400.0f, 300.0f);
float playerSpeed = 300.0f; // Скорость в пикселях в секунду

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Vertices coordinates
GLfloat vertices[] =
    {
        //     COORDINATES     /        COLORS      /   TexCoord  //
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // Lower left corner
        -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,  // Upper left corner
        0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // Upper right corner
        0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f   // Lower right corner
};

// Indices for vertices order
GLuint indices[] =
    {
        0, 2, 1, // Upper triangle
        0, 3, 2  // Lower triangle
};

void processInput(GLFWwindow *window, float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    glm::vec2 direction(0.0f);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        direction.y -= 1.0f; // Вверх -> Y уменьшается
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        direction.y += 1.0f; // Вниз  -> Y увеличивается
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        direction.x -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        direction.x += 1.0f;
    // Нормализуем вектор только если есть нажатие (деление на 0 вызовет NaN!)
    if (glm::length(direction) > 0.0f)
    {
        direction = glm::normalize(direction);
        playerPos += direction * playerSpeed * deltaTime;
    }
}

int main()
{
    // инициализация GLFW
    glfwInit();

    // говорим GLFW, какую версию GLFW мы используем
    // в этом случае мы используем OPENGl 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // говорим либе, что используем CORE profile
    // это значит, что мы используем современные ф-ции
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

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

    // Unbind all to prevent accidentally modifying them
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    // Текстура
    Texture crab("Textures/crabik/crabik_red.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    crab.texUnit(shaderProgram, "tex0", 0);

    Texture crab2("Textures/test_Texture/pop_cat.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    crab2.texUnit(shaderProgram, "tex0", 0);

    shaderProgram.Activate();

    // Получаем локации uniform-переменных до цикла
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "uModel");
    int projLoc = glGetUniformLocation(shaderProgram.ID, "uProjection");

    // Настраиваем ортографическую камеру (800x800, центр координат 0,0 посередине экрана)
    float scrWidth = 800.0f;
    float scrHeight = 800.0f;
    glm::mat4 projection = glm::ortho(0.0f, scrWidth, scrHeight, 0.0f, -1.0f, 1.0f);
    // Main while loop
    // Включаем смешивание цветов (достаточно вызвать один раз при инициализации)
    glEnable(GL_BLEND);
    // Устанавливаем стандартную формулу прозрачности
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    while (!glfwWindowShouldClose(window))
    {
        // 1. Расчет времени
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // 2. Ввод
        processInput(window, deltaTime);

        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        // Clean the back buffer and assign the new color to it
        glClear(GL_COLOR_BUFFER_BIT);

        // --- ВНУТРИ ЦИКЛА while ---
        shaderProgram.Activate();
        VAO1.Bind(); // <--- ОБЯЗАТЕЛЬНО привязываем VAO до отрисовки!

        // Рисуем первого краба
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(playerPos, 0.0f));
        model = glm::scale(model, glm::vec3(64.0f, 64.0f, 1.0f));

        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        glActiveTexture(GL_TEXTURE0); // Явно активируем 0-й слот
        crab.Bind();
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Рисуем второго персонажа (перезаписываем 0-й слот новой текстурой)
        glm::mat4 model2 = glm::mat4(1.0f);
        model2 = glm::translate(model2, glm::vec3(playerPos2, 0.0f));
        model2 = glm::scale(model2, glm::vec3(64.0f, 64.0f, 1.0f));

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model2));

        glActiveTexture(GL_TEXTURE0);
        crab2.Bind();
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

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
    crab.Delete();
    shaderProgram.Delete();
    // Delete window before ending the program
    glfwDestroyWindow(window);
    // Terminate GLFW before ending the program
    glfwTerminate();
    return 0;
}
