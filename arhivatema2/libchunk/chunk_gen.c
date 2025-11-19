#include "chunk.h"

char*** chunk_place_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
    if (x >= width || x < 0)
        return chunk;
    if (y >= height || y < 0)
        return chunk;
    if (z >= depth || z < 0)
        return chunk;
    chunk[x][y][z] = block;
    return chunk;
}

char*** chunk_fill_cuboid(
    char*** chunk, int width, int height, int depth,
    int x0, int y0, int z0, int x1, int y1, int z1, char block) {
    int i = 0, j = 0, k = 0;
    int min_width = 0, min_height = 0, min_depth = 0;
    if (x0 < x1)
        min_width = x0;
    else
        min_width = x1;
    if (y0 < y1)
        min_height = y0;
    else
        min_height = y1;
    if (z0 < z1)
        min_depth = z0;
    else
        min_depth = z1;
    for (i = min_width; i <= x0 || i <= x1; i++)
        for (j = min_height; j <= y0 || j <= y1; j++)
            for (k = min_depth; k <= z0 || k <= z1; k++)
                chunk_place_block(chunk, width, height, depth, i, j, k, block);
    return chunk;
}

char*** chunk_fill_sphere(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, double radius, char block) {
    int i = 0, j = 0, k = 0;
    for (i = 0; i <= width; i++)
        for (j = 0; j <= height; j++)
            for (k = 0; k <= depth; k++) {
                int lenght = 0;
                lenght = (x - i) * (x - i);
                lenght = lenght + (y - j) * (y - j);
                lenght = lenght + (z - k) * (z - k);
                if (lenght <= radius * radius)
                    chunk_place_block(chunk, width, height, depth, i, j, k, block);
            }
    return chunk;
}
