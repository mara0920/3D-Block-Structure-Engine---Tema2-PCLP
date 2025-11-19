#include "chunk.h"

char*** validation_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char target_block) {
        if (x < 0 || x >= width)
            return chunk;
        if (y < 0 || y >= height)
            return chunk;
        if (z < 0 || z >= depth)
            return chunk;
        if (chunk[x][y][z] == target_block) return chunk;
        chunk[x][y][z] = '4';
        return chunk;
}

char*** transform_chunk(
    char*** chunk, int width, int height, int depth,
    char old_block, char new_block) {
        int i = 0, j = 0, k = 0;
        for (i = 0; i < width; i++)
            for (j = 0; j < height; j++)
                for (k = 0; k < depth; k++)
                    if (chunk[i][j][k] == old_block)
                        chunk[i][j][k] = new_block;
        return chunk;
}

int transform_and_check_neighbour_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        if (x + 1 < width) {
            if (chunk[x + 1][y][z] == block) {
                chunk[x + 1][y][z] = '4';
                return 1;
            }
        }
        if (x - 1 >= 0) {
            if (chunk[x - 1][y][z] == block) {
                chunk[x - 1][y][z] = '4';
                return 1;
            }
        }
        if (z + 1 < depth) {
            if (chunk[x][y][z + 1] == block) {
                chunk[x][y][z + 1] = '4';
                return 1;
            }
        }
        if (z - 1 >= 0) {
            if (chunk[x][y][z - 1] == block) {
                chunk[x][y][z - 1] = '4';
                return 1;
            }
        }
        return 0;
}

int transform_and_check_near_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        if (x + 1 < width) {
            if (chunk[x + 1][y][z] == block) {
                chunk[x + 1][y][z] = '4';
                return 1;
            }
        }
        if (x - 1 >= 0) {
            if (chunk[x - 1][y][z] == block) {
                chunk[x - 1][y][z] = '4';
                return 1;
            }
        }
        if (z + 1 < depth) {
            if (chunk[x][y][z + 1] == block) {
                chunk[x][y][z + 1] = '4';
                return 1;
            }
        }
        if (z - 1 >= 0) {
            if (chunk[x][y][z - 1] == block) {
                chunk[x][y][z - 1] = '4';
                return 1;
            }
        }
        if (y + 1 < height) {
            if (chunk[x][y + 1][z] == block) {
                chunk[x][y + 1][z] = '4';
                return 1;
            }
        }
        if (y - 1 >= 0) {
            if (chunk[x][y - 1][z] == block) {
                chunk[x][y - 1][z] = '4';
                return 1;
            }
        }
        return 0;
}

char*** chunk_shell(
    char*** chunk, int width, int height, int depth,
    char target_block, char shell_block) {
        int i = 0, j = 0, k = 0;
        for (i = 0; i < width; i++)
            for (j = 0; j < height; j++)
                for (k = 0; k < depth; k++) {
                    if (chunk[i][j][k] == target_block) {
                        validation_block(chunk, width, height, depth, i, j + 1, k, target_block);
                        validation_block(chunk, width, height, depth, i, j - 1, k, target_block);
                        validation_block(chunk, width, height, depth, i, j, k + 1, target_block);
                        validation_block(chunk, width, height, depth, i, j, k - 1, target_block);
                        validation_block(chunk, width, height, depth, i + 1, j, k, target_block);
                        validation_block(chunk, width, height, depth, i - 1, j, k, target_block);
                        validation_block(chunk, width, height, depth, i - 1, j + 1, k, target_block);
                        validation_block(chunk, width, height, depth, i, j + 1, k + 1, target_block);
                        validation_block(chunk, width, height, depth, i + 1, j + 1, k, target_block);
                        validation_block(chunk, width, height, depth, i, j + 1, k - 1, target_block);
                        validation_block(chunk, width, height, depth, i - 1, j - 1, k, target_block);
                        validation_block(chunk, width, height, depth, i, j - 1, k + 1, target_block);
                        validation_block(chunk, width, height, depth, i + 1, j - 1, k, target_block);
                        validation_block(chunk, width, height, depth, i, j - 1, k - 1, target_block);
                        validation_block(chunk, width, height, depth, i - 1, j, k - 1, target_block);
                        validation_block(chunk, width, height, depth, i + 1, j, k - 1, target_block);
                        validation_block(chunk, width, height, depth, i - 1, j, k + 1, target_block);
                        validation_block(chunk, width, height, depth, i + 1, j, k + 1, target_block);
                    }
                }
        transform_chunk(chunk, width, height, depth, '4', shell_block);
        return chunk;
}

char*** chunk_fill_xz(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        int ok = 1;
        int i = 0, j = 0;
        char copy_block = chunk[x][y][z];
        chunk[x][y][z] = '4';
        while (ok == 1) {
            ok = 0;
            for (i = 0; i < width && ok == 0; i++)
                for (j = 0; j < depth && ok == 0; j++)
                    if (chunk[i][y][j] == '4')
                        ok = transform_and_check_neighbour_block(chunk, width, height, depth, i, y, j, copy_block);
        }
    transform_chunk(chunk, width, height, depth, '4', block);
    return chunk;
}

char*** chunk_fill(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        int ok = 1;
        int i = 0, j = 0, k = 0;
        char copy_block = chunk[x][y][z];
        chunk[x][y][z] = '4';
        while (ok == 1) {
            ok = 0;
            for (i = 0; i < width && ok == 0; i++)
                for (j = 0; j < height && ok == 0; j++)
                    for (k = 0; k < depth && ok == 0; k++)
                        if (chunk[i][j][k] == '4')
                            ok = transform_and_check_near_block(chunk, width, height, depth, i, j, k, copy_block);
        }
    transform_chunk(chunk, width, height, depth, '4', block);
    return chunk;
}
