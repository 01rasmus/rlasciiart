#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "rlaa/draw.h"
#include "rlaa/img.h"
#include "rlaa/lum.h"

void print_usage(const char *bin) {
    printf("usage: %s <image> <size> <palette>\n", bin);
}

int main(int argc, char **argv) {

    int res = 1;
    rlaa_img_t *img = NULL;
    rlaa_lum_map_t *lm = NULL;
    const char *filepath = NULL;
    const char *palette = NULL;
    long size = 0;

    //parse arguments
    for(int i = 1; i < argc; i++) {
        if(strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            res = 0;
            goto done;
        }
    }

    //we need 4 arguments
    int expected_arg_n = 4;
    if(argc < expected_arg_n) {
        fprintf(stderr, "error: expected %i arguments but got %i\n", expected_arg_n - 1, argc - 1);
        print_usage(argv[0]);
        goto done;
    }
    
    errno = 0;
    char *end;
    filepath = argv[1];
    size = strtol(argv[2], &end, 0);
    palette = argv[3];

    //check arguments
    if(!filepath) {
        fprintf(stderr, "error: the image file path '%s' is invalid\n", argv[1]);
        goto done;
    }

    if(errno == ERANGE || size > INT_MAX) {
        if(size > 0) {
            fprintf(stderr, "error: the size '%s' is invalid. value was too large\n", argv[2]);
        } else {
            fprintf(stderr, "error: the size '%s' is invalid. value was too small, and it cannot be zero or lower\n", argv[2]);
        }
        goto done;
    }

    if(size <= 0 || end != argv[2] + strlen(argv[2])){
        fprintf(stderr, "error: the size '%s' is invalid. it must be a positive integer\n", argv[2]);
        goto done;
    }

    if(!palette || strlen(palette) <= 1) {
        fprintf(stderr, "error: the palette '%s' is invalid. a palette must have at least 2 values\n", argv[3]);
        goto done;
    }

    //load the image
    img = rlaa_img_load(filepath, size);
    if(!img) {
        fprintf(stderr, "error: unable to load the image '%s'\n", filepath);
        goto done;
    }

    lm = rlaa_lum_map_from_img(img);
    if(!lm) {
        fprintf(stderr, "error: unable convert image to luminance map\n");
        goto done;
    }

    if(!rlaa_lum_map_apply_dithering(lm, strlen(palette))) {
        fprintf(stderr, "error: unable to apply dithering to the luminance map\n");
        goto done;
    }

    rlaa_draw_lum_map(lm, palette, stdout);
    res = 0;
done:
    rlaa_img_free(img);
    rlaa_lum_map_free(lm);
    return res;
}
