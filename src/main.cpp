//TODO: generowanie kostki mengera, mozliwosc zmiany koloru przez usera

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "shaderClass.h"
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "imgui.h"
#include "imgui_impl/imgui_impl_glfw.h"
#include "imgui_impl/imgui_impl_opengl3.h"

int windowWidth = 1920;
int windowHeight = 1080;
float aspectRatio = (float)windowWidth / (float)windowHeight;

float rotationX = 0.0f;
float rotationY = 0.0f;

//Rysowanie pojedynczego sześcianu
void drawCube(Shader& shaderProgram, VAO& vao, glm::mat4 model)
{
    int modelLoc = glGetUniformLocation(shaderProgram.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    vao.Bind();
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}

//Algorytm generowania kostki Mengera
void generateCube(Shader& shaderProgram, VAO& vao, glm::vec3 position, float size, int level)
{
    if (level == 0)
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, position);
        model = glm::scale(model, glm::vec3(size));
        drawCube(shaderProgram, vao, model);
        return;
    }

    //Krawedz kazdej kostki podzielona na 3 w 3D daje 27 kostek z czego pomijamy 7
    float newSize = size / 3.0f;
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            for (int k = -1; k <= 1; k++)
            {
                //nie rysujemy szescianow gdy na wspolrzednych wystepuja conajmniej 2 zera
                if (abs(i) + abs(j) + abs(k) > 1)
                {
                    //Ustalamy nową pozycję na podstawie poprzednich wspolrzednych przemnozonych przez nowy rozmiar i przesuniecie
                    glm::vec3 newPosition = position + glm::vec3(i * newSize, j * newSize, k * newSize);
                    generateCube(shaderProgram, vao, newPosition, newSize, level - 1);
                }
            }
        }
    }
}

int main()
{
    //Inicjalizacja i ustawienie biblioteki glfw
    if (!glfwInit())
    {
        std::cout << "Failed to initialioze glfw library "<< std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //Wspolrzedne wierzcholkow szescianu
    GLfloat vertices[] = {
        // x, y, z,             r, g, b
        // Przednia ściana
        -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f,

        // Tylna ściana
        -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 1.0f,   1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,   0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 0.5f, 0.0f,   0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,   0.5f, 1.0f, 0.5f,   1.0f, 1.0f,

        // Lewa ściana
        -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 1.0f,   0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,   0.5f, 1.0f, 0.5f,   0.0f, 1.0f,

        // Prawa ściana
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,   1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 0.5f, 0.0f,   1.0f, 1.0f,

        // Dolna ściana
        -0.5f, -0.5f, -0.5f,   1.0f, 0.0f, 1.0f,   0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,   1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,

        // Górna ściana
        -0.5f,  0.5f, -0.5f,   0.5f, 1.0f, 0.5f,   0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 0.5f, 0.0f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f
    };

    //Tablica kolejności przechodzenia po indeksach
    GLuint indices[] = {
        // Przednia ściana
        0, 1, 2,   2, 3, 0,
        // Tylna ściana
        4, 6, 5,   6, 4, 7,
        // Lewa ściana
        8, 9, 10,  10, 11, 8,
        // Prawa ściana
        12, 14, 13,  14, 12, 15,
        // Dolna ściana
        16, 17, 18,  18, 19, 16,
        // Górna ściana
        20, 22, 21,  22, 20, 23
    };

    //Okno i obszar renderowania

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Menger's Cube", nullptr, nullptr);

    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    gladLoadGL();

    glViewport(0, 0, windowWidth, windowHeight);

    // INICJALIZACJA IMGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    //Shadery i bufory VAO, VBO, EBO
    Shader shaderProgram("res/shaders/basic.vert", "res/shaders/basic.frag");
    VAO VAO1;
    VAO1.Bind();

    VBO VBO1(vertices, sizeof(vertices));
    EBO EBO1(indices, sizeof(indices));

    VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, 8*sizeof(GLfloat), nullptr);
    VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, 8*sizeof(GLfloat), (void*)(3*sizeof(GLfloat)));
    VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, 8*sizeof(GLfloat), (void*)(6*sizeof(GLfloat)));
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    //Tekstura
    int widthImg, heightImg, numColorChan;
    unsigned char* bytes = stbi_load("res/textures/stone.jpg", &widthImg, &heightImg, &numColorChan, 0);

    GLuint texture;
    glGenTextures(1, &texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, widthImg, heightImg, 0, GL_RGB, GL_UNSIGNED_BYTE, bytes);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);
    glBindTexture(GL_TEXTURE_2D, 0);

    GLuint tex0Uni = glGetUniformLocation(shaderProgram.ID, "tex0");
    shaderProgram.Activate();
    glUniform1i(tex0Uni, 0);

    glEnable(GL_DEPTH_TEST);

    //Zmienne dla usera
    int poziomRekurencji = 2;
    ImVec4 kolorKostki = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

    //Pętla główna
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents(); //Obsługa kolejki zdarzeń systemowych

        glClearColor(0.05f,0.05f,0.08f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderProgram.Activate();

        //Macierz view obrót i ustawienie
        glm::mat4 view = glm::mat4(1.0f);
        view = glm::translate(view, glm::vec3(1.0f, 0.0f, -4.0f));
        view = glm::rotate(view, glm::radians(rotationX), glm::vec3(1.0f, 0.0f, 0.0f));
        view = glm::rotate(view, glm::radians(rotationY), glm::vec3(0.0f, 1.0f, 0.0f));

        //Macierz projection - FOV, aspectRatio i "render distance"
        glm::mat4 proj = glm::mat4(1.0f);
        proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);


        int viewLoc = glGetUniformLocation(shaderProgram.ID, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

        int projLoc = glGetUniformLocation(shaderProgram.ID, "proj");
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(proj));

        glBindTexture(GL_TEXTURE_2D, texture);

        GLuint colorLoc = glGetUniformLocation(shaderProgram.ID, "customColor");
        glUniform3f(colorLoc, kolorKostki.x, kolorKostki.y, kolorKostki.z);

        generateCube(shaderProgram, VAO1, glm::vec3(0.0f, 0.0f, 0.0f), 1.5f, poziomRekurencji);

        // --- SEKCJA IMGUI ---
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImVec2 window_size = ImVec2(450, 150);
        ImGui::SetNextWindowSize(window_size);

        ImGui::Begin("Ustawienia Kostki");
        ImGui::SliderInt("Poziom rekurencji", &poziomRekurencji, 0, 4);
        ImGui::SliderFloat("Obrót Y", &rotationY, -180.0f, 180.0f);
        ImGui::SliderFloat("Obrót X", &rotationX, -180.0f, 180.0f);
        ImGui::ColorEdit3("Kolor kostki", (float*)&kolorKostki);

        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window); //Podmiana buforów back/front
    }

    //Zwalnianie zasobów
    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    glDeleteTextures(1, &texture);
    shaderProgram.Delete();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}