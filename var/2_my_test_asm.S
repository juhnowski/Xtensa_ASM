.section .text
.global my_test_asm
.type my_test_asm, @function

my_test_asm:
    entry a1, 32          // Стандартный вход
    // a2 = наше число N (приходит из C++)
    
    movi  a3, 0           // Обнуляем регистр для суммы (a3 = 0)

loop_start:
    loopnez a2, loop_end  // Запускаем цикл: выполнять a2 раз. Если a2=0, прыгнуть в loop_end
    add  a3, a3, a2       // Тело цикла: сумма = сумма + текущее N
    addi a2, a2, -1       // N = N - 1
loop_end:

    mov   a2, a3          // Переносим результат (сумму) в a2, чтобы C++ его увидел
    retw
