#pragma once

typedef struct rlaa_img_t rlaa_img_t;

typedef struct rlaa_lum_map_t {
    float *col;
    int width;
    int height;
} rlaa_lum_map_t;

rlaa_lum_map_t *rlaa_lum_map_from_img(const rlaa_img_t *img);
void rlaa_lum_map_free(rlaa_lum_map_t *lm);
int rlaa_lum_map_apply_dithering(rlaa_lum_map_t *lm, int palette_n);
