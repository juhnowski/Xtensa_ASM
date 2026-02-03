.section .text
.global my_test_asm
.type my_test_asm, @function

my_test_asm:
    // Попробуем реализовать формулу: (a * 2) + b - 5.
    // a2 = аргумент 'a' (вход)
    // a3 = аргумент 'b' (вход)
    entry a1, 32
    slli a2, a2, 1    // Сдвиг влево на 1 бит (это умножение на 2): a2 = a * 2
    add  a2, a2, a3   // Складываем: a2 = a2 + a3
    addi a2, a2, -5   // Вычитаем 5: a2 = a2 + (-5)
    
    retw              // Возврат (результат всегда в a2)
