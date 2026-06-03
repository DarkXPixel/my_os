/* Точка входа */
ENTRY(_start)

SECTIONS {
    /* Ядро грузится по адресу 1MB */
    . = 1M;

    /* Сначала multiboot заголовок */
    .multiboot ALIGN(4K) : {
        *(.multiboot)
    }

    /* Код */
    .text ALIGN(4K) : {
        *(.text)
    }

    /* Константы и строки */
    .rodata ALIGN(4K) : {
        *(.rodata)
    }

    /* Инициализированные данные */
    .data ALIGN(4K) : {
        *(.data)
    }

    /* Неинициализированные данные */
    .bss ALIGN(4K) : {
        *(COMMON)
        *(.bss)
    }
}