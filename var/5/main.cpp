#include <Arduino.h>
#include "fabgl.h"

extern "C" {
    void draw_line_asm(uint8_t * pixels, int width, int start_color);
}

fabgl::VGAController VGAController;
fabgl::Canvas        canvas(&VGAController);

// 1. Создаем буфер
uint8_t myLine[320];
uint8_t frameCounter = 0;

void setup() {
    Serial.begin(115200);
    VGAController.begin(GPIO_NUM_22, GPIO_NUM_19, GPIO_NUM_5, GPIO_NUM_23, GPIO_NUM_15);
    
    // Переключаемся на 60Hz. Это даст на 20% больше времени шине памяти
    VGAController.setResolution(VGA_320x200_60Hz, true); 
}

void loop() {
    int w = VGAController.getScreenWidth();
    int h = VGAController.getScreenHeight();

    // Рисуем в невидимый буфер
    for (int y = 0; y < h; ++y) {
        uint8_t * linePtr = (uint8_t *) VGAController.getScanline(y);
        if (linePtr) {
            draw_line_asm(linePtr, w, frameCounter + y);
        }
    }
    frameCounter++;

    // Ждем VSync и меняем буферы
    VGAController.swapBuffers(true);
}
