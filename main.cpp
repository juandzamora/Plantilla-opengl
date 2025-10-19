#include "imgui\imgui.h"
#include "imgui\imgui_impl_glfw.h"
#include "imgui\imgui_impl_opengl3.h"

#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>



void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    //Si presiona escape, la aplicacion se cierra. Si es igual a GLFW_RELEASE entonces no esta presionado
    //Solo detecta si el focus del usuario esta en la pestaña
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main()
{
    //Opengl usa funciones ya iniciadas en el sistema, para encontrarlas usa los punteros de las funciones
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //Crea un objeto ventana, voy a suponer que devuelve un puntero para que sea accesible desde la memoria heap para las funciones de opengl
    GLFWwindow* ventana = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
    if (ventana == NULL)
    {
        std::cout << "No se pudo inicializar GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(ventana);

    //Inicializa GLAD. La funcion glfwGetProcAddress le ayuda a encontrar la direccion de memoria de las funciones en el OS donde se ejecuta.
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "No se pudo inicializar GLAD" << std::endl;
        return -1;
    }    

    //Le contamos (chismoseamos) a opengl el espacio que tiene para renderizar, 
    //Las dos primeras variables son x=0 y y=0, es decir inicia arriba a la izquierda
    //Las otras dos son el tamaño de la ventana que definimos en la variable window
    //Opengl va a transformar las coordenadas para que en la pantalla, tambien se puedne usar valor distintos a ver que pasa xd
    glViewport(0, 0, 800, 600);

    //Para ajustar el viewport cada vez que se modifica el tamaño de la pantalla
    glfwSetFramebufferSizeCallback(ventana, framebuffer_size_callback);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(ventana, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
    ImGui_ImplOpenGL3_Init();

    //Este while es donde se ejecuta la pantalla en si. La cantidad de veces que pueda repetirse en un segundo es lo que conocemos como fps.
    //Detecta si hay alguna accion que requiera terminar la aplicación
    while(!glfwWindowShouldClose(ventana))
    {
        /*Input*/
        //Verifica si se presiona escape para cerrar la pestaña, basicamente revisamos cada frame si un boton se presiono.
        processInput(ventana);

        /*Render*/
        //Se selecciona un color para reemplazar todos los bits de la pantalla con el
        //glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        //Se limpian todos los bits de la pantalla
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::ShowDemoWindow();



        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        /*Verifica eventos e intercambia el buffer*/
        //Cambia el buffer anterior por el buffer nuevo. El buffer es donde se registran los cambios a cada pixel de pantalla
        //Es mas como "actualiza la pantalla".
        //Recomendable usar doble buffer
        glfwSwapBuffers(ventana);
        
        //Verifica si hubo algun evento fue activado(mouse, teclado, etc)(se pueden declarar por metodos de callback)
        glfwPollEvents();    
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    //Limpia todos los recursos de opengl, luego de eso, muere
	glfwTerminate();
    return 0;
}