#include <Arduino.h>
#include "fabgl.h"

extern "C" {
    void draw_line_asm(uint8_t * pixels, int width, int start_color);
}

fabgl::VGAController VGAController;

const int SPRITE_W = 128;
const int SPRITE_H = 128;
uint8_t spriteData[SPRITE_W * SPRITE_H] __attribute__((aligned(4)));

// 1. Создаем объект Bitmap, который описывает структуру данных
fabgl::Bitmap myBitmap(SPRITE_W, SPRITE_H, spriteData, fabgl::PixelFormat::RGBA2222); 

// 2. Создаем объект спрайта
fabgl::Sprite mySprite;

void setup() {
    Serial.begin(115200);

    VGAController.begin(GPIO_NUM_22, GPIO_NUM_19, GPIO_NUM_5, GPIO_NUM_23, GPIO_NUM_15);
    VGAController.setResolution(VGA_320x200_75Hz); 

    // Заполняем текстуру вашим ASM
    for (int y = 0; y < SPRITE_H; ++y) {
        draw_line_asm(&spriteData[y * SPRITE_W], SPRITE_W, y + 50); 
    }

    // Привязываем Bitmap к спрайту
    mySprite.addBitmap(&myBitmap);
    mySprite.visible = true;
    mySprite.x = 100;
    mySprite.y = 30;

    // Передаем адрес конкретного объекта и количество (1)
    // Шаблон сам вычислит sizeof(fabgl::Sprite)
    VGAController.setSprites(&mySprite, 1);
}


void loop() {
    static int dx = 1;
    static int dy = 1;

    mySprite.x += dx;
    mySprite.y += dy;

    if (mySprite.x <= 0 || mySprite.x >= VGAController.getScreenWidth() - SPRITE_W) dx = -dx;
    if (mySprite.y <= 0 || mySprite.y >= VGAController.getScreenHeight() - SPRITE_H) dy = -dy;

    VGAController.refreshSprites();

    delay(10); 
}
