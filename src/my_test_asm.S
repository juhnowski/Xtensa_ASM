.section .text
.global draw_line_asm
.type draw_line_asm, @function

draw_line_asm:
    entry a1, 32
    // a2 = ptr, a3 = width, a4 = start_color (пришло из C++)
    
line_loop:
    loopnez a3, line_end
    s8i   a4, a2, 0       
    addi  a2, a2, 1       
    addi  a4, a4, 1       // Плавный градиент
line_end:

    retw