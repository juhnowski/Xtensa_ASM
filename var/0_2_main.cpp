#include <Arduino.h>
#include "fabgl.h"

extern "C" {
    int my_test_asm(int a);
    //int my_test_asm(int a, int b); // Исправляем на два аргумента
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
    
    int res = my_test_asm(10); // (10 * 2) + 20 - 5 = 35


    // Теперь используем стандартный printf терминала
    Display.println("NEC LCD 1501 + T-micro32");
    Display.printf("Result: %d\n", res);
    Display.println("");
    Display.println("========================");
    // Display.printf("ASM Test: %d + 7 = %d\n", input_val, result);
}

void loop() {}
