typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned int       size_t;

#define NULL ((void*)0)
// VGA текстовый буфер находится по адресу 0xB8000
// Каждый символ = 2 байта: [символ][атрибут]
// Атрибут: старшие 4 бита = фон, младшие 4 = цвет текста

#define VGA_ADDRESS  0xB8000
#define VGA_WIDTH    80
#define VGA_HEIGHT   25

// Цвета VGA
typedef enum {
    COLOR_BLACK         = 0,
    COLOR_BLUE          = 1,
    COLOR_GREEN         = 2,
    COLOR_CYAN          = 3,
    COLOR_RED           = 4,
    COLOR_MAGENTA       = 5,
    COLOR_BROWN         = 6,
    COLOR_LIGHT_GREY    = 7,
    COLOR_DARK_GREY     = 8,
    COLOR_LIGHT_BLUE    = 9,
    COLOR_LIGHT_GREEN   = 10,
    COLOR_LIGHT_CYAN    = 11,
    COLOR_LIGHT_RED     = 12,
    COLOR_LIGHT_MAGENTA = 13,
    COLOR_LIGHT_BROWN   = 14,  // жёлтый
    COLOR_WHITE         = 15,
} vga_color;

// Указатель на VGA буфер
static uint16_t* vga_buffer = (uint16_t*)VGA_ADDRESS;
static size_t    terminal_row    = 0;
static size_t    terminal_col    = 0;
static uint8_t   terminal_color  = 0;

// Создаём атрибутный байт из двух цветов
static inline uint8_t make_color(vga_color fg, vga_color bg) {
    return fg | (bg << 4);
}

// Создаём VGA символ (символ + атрибут в одном uint16_t)
static inline uint16_t make_vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

// Очистка экрана
void terminal_clear(void) {
    terminal_color = make_color(COLOR_LIGHT_GREY, COLOR_BLACK);
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[y * VGA_WIDTH + x] = make_vga_entry(' ', terminal_color);
        }
    }
    terminal_row = 0;
    terminal_col = 0;
}

// Установить цвет текста
void terminal_set_color(vga_color fg, vga_color bg) {
    terminal_color = make_color(fg, bg);
}

// Перенос строки при достижении края или \n
static void terminal_newline(void) {
    terminal_col = 0;
    if (++terminal_row == VGA_HEIGHT) {
        // Простой скролл: сдвигаем всё вверх на одну строку
        for (size_t y = 0; y < VGA_HEIGHT - 1; y++) {
            for (size_t x = 0; x < VGA_WIDTH; x++) {
                vga_buffer[y * VGA_WIDTH + x] = vga_buffer[(y+1) * VGA_WIDTH + x];
            }
        }
        // Очищаем последнюю строку
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(VGA_HEIGHT-1) * VGA_WIDTH + x] = make_vga_entry(' ', terminal_color);
        }
        terminal_row = VGA_HEIGHT - 1;
    }
}

// Вывод одного символа
void terminal_putchar(char c) {
    if (c == '\n') {
        terminal_newline();
        return;
    }
    if (c == '\r') {
        terminal_col = 0;
        return;
    }

    vga_buffer[terminal_row * VGA_WIDTH + terminal_col] = make_vga_entry(c, terminal_color);

    if (++terminal_col == VGA_WIDTH) {
        terminal_newline();
    }
}

// Вывод строки
void terminal_print(const char* str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        terminal_putchar(str[i]);
    }
}

// Вывод числа (десятичного)
void terminal_print_int(int num) {
    if (num < 0) {
        terminal_putchar('-');
        num = -num;
    }
    if (num == 0) {
        terminal_putchar('0');
        return;
    }

    char buf[20];
    int  len = 0;
    while (num > 0) {
        buf[len++] = '0' + (num % 10);
        num /= 10;
    }
    // Цифры в буфере в обратном порядке
    for (int i = len - 1; i >= 0; i--) {
        terminal_putchar(buf[i]);
    }
}

// Точка входа ядра
void kernel_main(void) {
    terminal_clear();

    // Приветствие
    terminal_set_color(COLOR_LIGHT_GREEN, COLOR_BLACK);
    terminal_print("==============================\n");

    terminal_set_color(COLOR_WHITE, COLOR_BLACK);
    terminal_print("       Welcome to MyOS!\n");

    terminal_set_color(COLOR_LIGHT_GREEN, COLOR_BLACK);
    terminal_print("==============================\n\n");

    // Информация
    terminal_set_color(COLOR_LIGHT_CYAN, COLOR_BLACK);
    terminal_print("Kernel loaded successfully.\n");

    terminal_set_color(COLOR_LIGHT_GREY, COLOR_BLACK);
    terminal_print("VGA buffer address: 0xB8000\n");

    // terminal_set_color(COLOR_YELLOW, COLOR_BLACK);  // нет такого, будет неверный цвет
    terminal_set_color(COLOR_LIGHT_BROWN, COLOR_BLACK);
    terminal_print("Architecture: x86\n");

    terminal_set_color(COLOR_WHITE, COLOR_BLACK);
    terminal_print("\nSystem is running. Version: ");

    terminal_set_color(COLOR_LIGHT_RED, COLOR_BLACK);
    terminal_print_int(1);
    terminal_putchar('.');
    terminal_print_int(0);

    terminal_set_color(COLOR_LIGHT_GREY, COLOR_BLACK);
    terminal_print("\n\nHalting...");
}