#pragma once
#include <stddef.h>

typedef struct rlaa_img_t {
    float *col;
    int width;
    int height;
    int channels;
} rlaa_img_t;

rlaa_img_t *rlaa_img_load(const char *filename, int size);
float *rlaa_img_get_pixel(const rlaa_img_t *img, int x, int y);
int rlaa_img_get_comp_count(const rlaa_img_t *img);
int rlaa_img_get_comps_per_pixel(const rlaa_img_t *img);
void rlaa_img_free(rlaa_img_t *img);
