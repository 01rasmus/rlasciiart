#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "rlaa/draw.h"
#include "rlaa/lum.h"

void rlaa_draw_lum_map(const rlaa_lum_map_t *lm, const char *palette, FILE *out) {
    int char_count = strlen(palette);

    for(int y = 0; y < lm->height; y++) {
        for(int x = 0; x < lm->width; x++) {
            int offset = y * lm->width + x;
            float value = 1.0 - lm->col[offset];
            int index = (int)roundf(value * (char_count - 1));
            fputc(palette[index], out);
        }
        fputc('\n', out);
    }
}

char *rlaa_draw_lum_map_to_str(const rlaa_lum_map_t *lm, const char *palette) {
    int char_count = strlen(palette);
    int str_len = (lm->width + 1) * lm->height; //add one to the width because each line needs a '\n' character
    char *str = calloc(str_len + 1, sizeof(char));
    if(!str) {
        return NULL;
    }
    int i = 0;

    for(int y = 0; y < lm->height; y++) {
        for(int x = 0; x < lm->width; x++) {
            int offset = y * lm->width + x;
            float value = 1.0 - lm->col[offset];
            int index = (int)roundf(value * (char_count - 1));
            str[i++] = palette[index];
        }
        str[i++] = '\n';
    }

    return str;
}
