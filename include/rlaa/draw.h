#pragma once
#include <stdio.h>

typedef struct rlaa_lum_map_t rlaa_lum_map_t;

void rlaa_draw_lum_map(const rlaa_lum_map_t *lm, const char *palette, FILE *out);

/**
 * returns a heap allocated string. needs to be freed by the caller
 */
char *rlaa_draw_lum_map_to_str(const rlaa_lum_map_t *lm, const char *palette);
