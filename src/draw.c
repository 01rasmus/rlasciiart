#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "rlaa/draw.h"
#include "rlaa/lum.h"

void rlaa_draw_lum_map(const rlaa_lum_map_t *lm, const char *palette) {
    int char_count = strlen(palette);

    for(int y = 0; y < lm->height; y++) {
        for(int x = 0; x < lm->width; x++) {
            int offset = y * lm->width + x;
            float value = 1.0 - lm->col[offset];
            int index = (int)roundf(value * (char_count - 1));
            putchar(palette[index]);
        }
        putchar('\n');
    }

    puts("\x1b[0m");
}
