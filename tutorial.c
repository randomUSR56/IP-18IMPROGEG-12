#include "terminal_draw.h"

int main(void) {

    clear_screen();

    Color color = BLUE;
    int x = 1;

    while (1)
    {
        printf("%d", color);
        draw_char(x, 3, '*', color);
        sleep_ms(1000);
        clear_screen();
        ++x;
        ++color;
    }

    return 0;
}