#include <stdlib.h>
#include <math.h>
#include "rlaa/img.h"
#include "rlaa/lum.h"

static inline float closest_palette_value(float value, int n) {
    return roundf(value * (n - 1)) / (n - 1);
}

static inline float calculate_luminance(const float *pixel) {
    float r = pixel[0];
    float g = pixel[1];
    float b = pixel[2];
    return sqrtf(0.299 * powf(r, 2) + 0.587 * powf(g, 2) + 0.114 * powf(b, 2));
}

rlaa_lum_map_t *rlaa_lum_map_from_img(const rlaa_img_t *img) {
    rlaa_lum_map_t *lm = calloc(1, sizeof(*lm));
    if(!lm) {
        goto err;
    }

    lm->col = malloc(img->width * img->height * sizeof(*lm->col));
    if(!lm->col) {
        goto err;
    }

    //convert to luminance map
    for(int y = 0; y < img->height; y++) {
        for(int x = 0; x < img->width; x++) {
            int offset = y * img->width + x;
            lm->col[offset] = calculate_luminance(img->col + offset * img->channels);
        }
    }

    //set width and height
    lm->width = img->width;
    lm->height = img->height;
    return lm;
err:
    rlaa_lum_map_free(lm);
    return NULL;
}

int rlaa_lum_map_apply_dithering(rlaa_lum_map_t *lm, int palette_n) {

    if(palette_n < 2 || !lm) {
        return 0;
    }

    int w = lm->width;
    int h = lm->height;

    for(int y = 0; y < h; y++) {
        for(int x = 0; x < w; x++) {
            int index = y * w + x;
            float o = lm->col[index];
            float n = closest_palette_value(o, palette_n);
            lm->col[index] = n;
            float err = o - n;

            if(x + 1 < w) {
                lm->col[index + 1] += err * 7.0 / 16.0;
            }
            if(y + 1 < h) {
                if(x > 0) {
                    lm->col[index + w - 1] += err * 3.0 / 16.0;
                }
                lm->col[index + w] += err * 5.0 / 16.0;
                if(x + 1 < w) {
                    lm->col[index + w + 1] += err * 1.0 / 16.0;
                }
            }
        }
    }

    return 1;
}

void rlaa_lum_map_free(rlaa_lum_map_t *lm) {
    if(!lm) {
        return;
    }

    free(lm->col);
    free(lm);
}
