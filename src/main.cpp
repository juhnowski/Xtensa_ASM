#include <Arduino.h>
#include "fabgl.h"
// #include "esp_heap_caps.h" // Больше не нужен

extern "C" {
    void draw_line_asm(uint8_t * pixels, int width, int start_color);
}

fabgl::VGAController VGAController;

const int SPRITE_W = 128;
const int SPRITE_H = 128;
// Возвращаемся к статическому массиву, выровненному по 4 байта
uint8_t spriteData[SPRITE_W * SPRITE_H] __attribute__((aligned(4))); 

// 1. Создаем объект Bitmap
fabgl::Bitmap myBitmap(SPRITE_W, SPRITE_H, spriteData, fabgl::PixelFormat::RGBA2222); 

// 2. Создаем объект спрайта
fabgl::Sprite mySprite;

void setup() {
    Serial.begin(115200);

    VGAController.begin(GPIO_NUM_22, GPIO_NUM_19, GPIO_NUM_5, GPIO_NUM_23, GPIO_NUM_15);
    VGAController.setResolution(VGA_320x200_75Hz); 

    // !!! ASM-код вызывается ТОЛЬКО ЗДЕСЬ !!!
    // Заполняем текстуру один раз
    for (int y = 0; y < SPRITE_H; ++y) {
        draw_line_asm(&spriteData[y * SPRITE_W], SPRITE_W, y + 50); 
    }

    // 3. Данные уже привязаны при инициализации Bitmap

    // 4. Привязываем Bitmap к спрайту
    mySprite.addBitmap(&myBitmap);
    mySprite.visible = true;
    mySprite.x = 100;
    mySprite.y = 30;

    // 5. Регистрируем единственный объект спрайта в контроллере
    VGAController.setSprites(&mySprite, 1);
}

void loop() {
    static int dx = 1;
    static int dy = 1;

    // mySprite.x и mySprite.y обновляются, но данные в spriteData не меняются
    mySprite.x += dx;
    mySprite.y += dy;

    if (mySprite.x <= 0 || mySprite.x >= VGAController.getScreenWidth() - SPRITE_W) dx = -dx;
    if (mySprite.y <= 0 || mySprite.y >= VGAController.getScreenHeight() - SPRITE_H) dy = -dy;

    VGAController.refreshSprites();

    delay(10); 
}
