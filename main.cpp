#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
extern "C" {
    __declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

void stress_vram() {
    unsigned int tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    std::vector<unsigned char> data(2048 * 2048 * 4, (unsigned char)(rand() % 255));
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 2048, 2048, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    glDeleteTextures(1, &tex);
}

int main() {
    srand(time(NULL));
    if (!glfwInit()) return -1;

    // Ventana oculta o pequeña para maximizar FPS
    GLFWwindow* window = glfwCreateWindow(1024, 768, "POWER VIRUS - MAX GPU STRESS", NULL, NULL);
    if (!window) return -1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0); // V-Sync OFF

    // Habilitar mezcla de colores (Blit/Blending) - Esto consume muchisima energia
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    std::cout << "--- POWER VIRUS ACTIVADO ---" << std::endl;
    std::cout << "Objetivo: Saturar ROPs y Ancho de Banda de Memoria." << std::endl;

    double lastLog = glfwGetTime();
    int frames = 0;
    int mode = 1; // 1: Sustained, 2: Ultra Strobe

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        frames++;

        if (now - lastLog > 2.0) {
            std::cout << "MODO: " << (mode == 1 ? "SUSTAINED (1000 layers)" : "MEGA-STROBE (2000 vs 0)") << std::endl;
            lastLog = now;
            mode = (mode == 1) ? 2 : 1;
        }

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Determinamos cuantas capas dibujar para este frame
        int layers = 0;
        if (mode == 1) {
            layers = 1000; // Carga sostenida brutal
        } else {
            // Modo Martillo: Un frame dibuja 2000 capas, el siguiente NADA
            layers = (frames % 2 == 0) ? 2000 : 0;
        }

        // Dibujo de capas superpuestas para forzar el "Overdraw"
        glBegin(GL_QUADS);
        for(int i = 0; i < layers; i++) {
            // Color aleatorio con transparencia para forzar calculos de mezcla
            glColor4f((float)(rand()%100)/100.0f, 
                      (float)(rand()%100)/100.0f, 
                      (float)(rand()%100)/100.0f, 
                      0.1f);
            
            // Dibujamos un cuadrado que cubre toda la pantalla
            glVertex2f(-1.0f, -1.0f);
            glVertex2f( 1.0f, -1.0f);
            glVertex2f( 1.0f,  1.0f);
            glVertex2f(-1.0f,  1.0f);
        }
        glEnd();

        // Stress de VRAM mas agresivo (cada 10 frames)
        if (frames % 10 == 0) stress_vram();

        glfwSwapBuffers(window);
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) break;
    }

    glfwTerminate();
    return 0;
}
