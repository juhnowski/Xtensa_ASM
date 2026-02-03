.section .text
.global my_test_asm   # Имя должно быть точно таким же, как в extern "C"

my_test_asm:
    entry a1, 32       # Стандартное начало для Xtensa
    movi  a3, 7        # Положим 7 в регистр a3
    add   a2, a2, a3   # Сложим входное значение (a2) с семеркой
    retw               # Возврат (результат остается в a2)
