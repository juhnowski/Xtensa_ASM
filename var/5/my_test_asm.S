.section .text
.align 4          // Выравнивание кода
.global draw_line_asm
.type draw_line_asm, @function

draw_line_asm:
    entry a1, 32
    
    // Упаковка 4 пикселей [C][C][C][C]
    extui a4, a4, 0, 8
    slli  a5, a4, 8
    or    a4, a4, a5
    slli  a5, a4, 16
    or    a4, a4, a5      
    
    srli  a3, a3, 2       

line_loop:
    loopnez a3, line_end
    s32i  a4, a2, 0       
    addi  a2, a2, 4
    // Без инкремента внутри — строгая полоса
line_end:

    retw
