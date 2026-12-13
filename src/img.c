#include <stdlib.h>
#define STB_IMAGE_RESIZE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#include "ext/stb_image_resize2.h"
#include "ext/stb_image.h"
#include "rlaa/img.h"

rlaa_img_t *rlaa_img_load(const char *filename, int size) {
    float *tmp = NULL;
    rlaa_img_t *img = malloc(sizeof(rlaa_img_t));
    if(!img) {
        goto err;
    }

    //load the image
    int channels = 4;
    int x;
    int y;
    tmp = stbi_loadf(filename, &x, &y, NULL, channels);
    if(!tmp) {
        goto err;
    }

    //calculate the new size
    float ratio = 48.0 / 22.0;
    float w = (int)x * ratio;
    float h = (int)y;
    float scale = (float)size / w;
    int width = size;
    int height = (int)((float)h * scale);

    //now resize it
    img->col = malloc(width * height * channels * sizeof(*tmp));
    if(!img->col) {
        goto err;
    }

    stbir_resize_float_linear(tmp, x, y, 0, img->col, width, height, 0, STBIR_RGBA);
    img->width = width;
    img->height = height;
    img->channels = channels;

    stbi_image_free(tmp);
    return img;
err:
    stbi_image_free(tmp);
    rlaa_img_free(img);
    return NULL;
}

float *rlaa_img_get_pixel(const rlaa_img_t *img, int x, int y) {
    int offset = (y * img->height + x) * sizeof(*img->col) * img->channels;
    return img->col + offset;
}

int rlaa_img_get_comp_count(const rlaa_img_t *img) {
    return img->width * img->height * img->channels;
}

int rlaa_img_get_comps_per_pixel(const rlaa_img_t *img) {
    return img->channels;
}

void rlaa_img_free(rlaa_img_t *img) {
    if(!img) {
        return;
    }
    free(img->col);
    free(img);
}
