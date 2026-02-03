#include <Arduino.h>
#include "fabgl.h"

extern "C" {
    int my_test_asm(int* data); 
}

// 1. Создаем контроллер видеокарты
fabgl::VGAController VGAController;
// 2. Создаем терминал, который будет рисовать на этой видеокарте
fabgl::Terminal      Display;

void setup() {
    // Инициализация графики
    VGAController.begin();
    VGAController.setResolution(VGA_640x480_60Hz);
    
    // Привязываем терминал к контроллеру
    Display.begin(&VGAController);
    
    int myData[2] = {10, 20};
    my_test_asm(myData); 
    Display.printf("Array: [%d, %d]\n", myData[0], myData[1]);
}

void loop() {}
