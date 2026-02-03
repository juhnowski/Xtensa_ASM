#include <Arduino.h>
#include "fabgl.h"

extern "C" {
    void draw_line_asm(uint8_t * pixels, int width, int start_color);
}

fabgl::VGAController VGAController;
fabgl::Canvas        canvas(&VGAController);

// 1. Создаем буфер
uint8_t myLine[320];

void setup() {
    Serial.begin(115200);
    VGAController.begin(GPIO_NUM_22, GPIO_NUM_19, GPIO_NUM_5, GPIO_NUM_23, GPIO_NUM_15);
    VGAController.setResolution(VGA_320x200_75Hz);
    
    delay(2000); 
    canvas.clear();

    // 2. Заполняем массив через ASM
    draw_line_asm(myLine, 320, 0); 

    // 3. Оформляем массив как структуру Bitmap
    // Формат Native (8bpp), ширина 320, высота 1
    fabgl::Bitmap bitmap(320, 1, myLine, fabgl::PixelFormat::Native);

    // 4. Рисуем эту "картинку" построчно
    for (int y = 0; y < 200; ++y) {
        canvas.drawBitmap(0, y, &bitmap);
    }

    Serial.println("Final ASM attempt...");
}

uint8_t frameCounter = 0;

void loop() {
    // Передаем frameCounter как начальный цвет
    draw_line_asm(myLine, 320, frameCounter++);

    fabgl::Bitmap bitmap(320, 1, myLine, fabgl::PixelFormat::Native);

    for (int y = 0; y < 200; ++y) {
        canvas.drawBitmap(0, y, &bitmap);
    }
    
    // Скорость анимации зависит от delay
    delay(5); 
}