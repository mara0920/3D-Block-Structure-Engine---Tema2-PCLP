#include "chunk.h"
#include <stdlib.h>

int max_chunk_height(
    char*** chunk, int width, int height, int depth) {
    int x = 0, y = 0, z = 0;
    for (y = height - 1; y >= 0; y--)
        for (x = 0; x < width; x++)
            for (z = 0; z < depth; z++)
                if (chunk[x][y][z] != BLOCK_AIR)
                    return y + 1;
    return 0;
}

int max_drop(char*** chunk, int width, int height, int depth) {
    int x = 0, y = 0, z = 0;
    int i = 0, length = 0;

    int min_length = MAX_DROP_LENGTH;
    for (x = 0; x < width; x++)
        for (y = 0; y < height; y++)
            for (z = 0; z < depth; z++)
                if (chunk[x][y][z] == BLOCK_MAGIC_GRASS
                    || chunk[x][y][z] == BLOCK_MAGIC_WOOD
                    || chunk[x][y][z] == BLOCK_MAGIC_STONE) {
                    length = 0;
                    int done = 0;
                    for (i = y - 1; i >= 0 && done == 0; i--)
                        if (chunk[x][i][z] == BLOCK_AIR || chunk[x][i][z] == BLOCK_MAGIC_GRASS
                            || chunk[x][i][z] == BLOCK_MAGIC_WOOD || chunk[x][i][z] == BLOCK_MAGIC_STONE)
                            length++;
                        else
                            done = 1;
                    if (min_length > length)
                        min_length = length;
                }

    return min_length;
}

char*** chunk_move(
    char*** chunk, int width, int height, int depth, int* ok) {
    int drop_length = max_drop(chunk, width, height, depth);
    int x = 0, y = 0, z = 0;

    if (drop_length == 0)
        return chunk;

    *ok = 1;

    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            for (z = 0; z < depth; z++) {
                if (chunk[x][y][z] == BLOCK_MAGIC_GRASS) {
                    chunk[x][y - drop_length][z] = BLOCK_GRASS;
                    chunk[x][y][z] = BLOCK_AIR;
                } else if (chunk[x][y][z] == BLOCK_MAGIC_WOOD) {
                    chunk[x][y - drop_length][z] = BLOCK_WOOD;
                    chunk[x][y][z] = BLOCK_AIR;
                } else if (chunk[x][y][z] == BLOCK_MAGIC_STONE) {
                    chunk[x][y - drop_length][z] = BLOCK_STONE;
                    chunk[x][y][z] = BLOCK_AIR;
                }
            }

    return chunk;
}

char*** unite_objects(char*** chunk, int width, int height, int depth) {
    int complet = 0;
    int i = 0, j = 0, k = 0;
    while (!complet) {
        complet = 1;
        for (i = 0; i < width; i++) {
            for (j = 0; j < height; j++) {
                for (k = 0; k < depth; k++) {
                    if (chunk[i][j][k] == BLOCK_MAGIC_GRASS || chunk[i][j][k] == BLOCK_MAGIC_WOOD
                        || chunk[i][j][k] == BLOCK_MAGIC_STONE) {
                        if (j - 1 >= 0) {
                            if (chunk[i][j-1][k] == BLOCK_GRASS) {
                                chunk_fill(chunk, width, height, depth, i, j - 1, k, BLOCK_MAGIC_GRASS);
                                complet = 0;
                            } else if (chunk[i][j - 1][k] == BLOCK_WOOD) {
                                chunk_fill(chunk, width, height, depth, i, j - 1, k, BLOCK_MAGIC_WOOD);
                                complet = 0;
                            } else if (chunk[i][j - 1][k] == BLOCK_STONE) {
                                chunk_fill(chunk, width, height, depth, i, j - 1, k, BLOCK_MAGIC_STONE);
                                complet = 0;
                            }
                        }
                    }
                }
            }
        }
    }

    return chunk;
}

int check_behind(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z) {
    if (x - 1 >= 0) {
        if (chunk[x - 1][y][z] == chunk[x][y][z])
            return 0;
    }
    if (y - 1 >= 0) {
        if (chunk[x][y - 1][z] == chunk[x][y][z])
            return 0;
    }
    if (z - 1 >= 0) {
        if (chunk[x][y][z - 1] == chunk[x][y][z])
            return 0;
    }
    return 1;
}

char*** chunk_rotate_y(
    char*** chunk, int width, int height, int depth) {
    int new_width = 0, new_height = 0, new_depth = 0;
    int x = 0, y = 0, z = 0;
    new_depth = width;
    new_width = depth;
    new_height = height;

    char*** new_chunk = malloc(new_width * sizeof *new_chunk);
    for (x = 0; x < new_width; x++) {
        new_chunk[x] = malloc(new_height * sizeof **new_chunk);
        for (y = new_height-1; y >= 0; y--) {
            new_chunk[x][y] = malloc(new_depth * sizeof ***new_chunk);
            for (int z = 0; z < new_depth; z++)
                new_chunk[x][y][z] = 0;
        }
    }

    for (x = 0; x < new_width; x++)
        for (y = 0; y < new_height; y++)
            for (z = 0; z < new_depth; z++)
                new_chunk[x][y][z] = chunk[z][y][new_width - 1 - x];

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            free(chunk[x][y]);
        }
        free(chunk[x]);
    }
    free(chunk);
    return new_chunk;
}

char*** chunk_apply_gravity(
    char*** chunk, int width, int height, int depth, int* new_height) {
    int new_width = width, new_depth = depth;
    int x = 0, y = 0, z = 0;

    int ok = 1;
    while (ok) {
        ok = 0;
        for (y = 0; y < height; y++)
            for (x = 0; x < width; x++)
                for (z = 0; z < depth; z++)
                    if (check_behind(chunk, width, height, depth, x, y, z)) {
                        if (chunk[x][y][z] != BLOCK_AIR) {
                            if (chunk[x][y][z] == BLOCK_GRASS) {
                                chunk_fill(chunk, width, height, depth, x, y, z, BLOCK_MAGIC_GRASS);
                            } else if (chunk[x][y][z] == BLOCK_WOOD) {
                                chunk_fill(chunk, width, height, depth, x, y, z, BLOCK_MAGIC_WOOD);
                            } else if (chunk[x][y][z] == BLOCK_STONE) {
                                chunk_fill(chunk, width, height, depth, x, y, z, BLOCK_MAGIC_STONE);
                            }

                            unite_objects(chunk, width, height, depth);

                            chunk_move(chunk, width, height, depth, &ok);

                            transform_chunk(chunk, width, height, depth, BLOCK_MAGIC_GRASS, BLOCK_GRASS);
                            transform_chunk(chunk, width, height, depth, BLOCK_MAGIC_WOOD, BLOCK_WOOD);
                            transform_chunk(chunk, width, height, depth, BLOCK_MAGIC_STONE, BLOCK_STONE);
                        }
                    }
    }

    *new_height = max_chunk_height(chunk, width, height, depth);

    for (x = 0; x < width; x++) {
        for (y = *new_height; y < height; y++) {
            free(chunk[x][y]);
        }
    }

    return chunk;
}

