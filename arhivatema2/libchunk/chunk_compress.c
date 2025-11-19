#include "chunk.h"
#include <stdlib.h>

unsigned char* chunk_encode(
    char*** chunk, int width, int height, int depth,
    int* length) {
    unsigned char* bites_vector = calloc(width * height * depth, sizeof(unsigned char));

    int run_length = 0, index = 0;
    char first_block = chunk[0][0][0];
    for (int y = 0; y < height; y++) {
        for (int z = 0; z < depth; z++) {
            for (int x = 0; x < width; x++) {
                if (first_block == chunk[x][y][z] && run_length < MAX_RUN_LENGTH) {
                    run_length++;
                } else {
                    if (run_length < MAX_SIMPLE_RUN_LENGTH) {
                        bites_vector[index] = (first_block << MATERIAL_BITS);
                        bites_vector[index] = bites_vector[index] + run_length;
                    } else {
                        bites_vector[index] = first_block << MATERIAL_BITS;
                        bites_vector[index] = bites_vector[index] + MAX_SIMPLE_RUN_LENGTH;
                        for (int i = POSITIONS_OF_BITS; i >= NUMBER_OF_BITS; i--) {
                            int position = i % NUMBER_OF_BITS;
                            bites_vector[index] = bites_vector[index] + (((run_length >> i) & 1)<< position);
                        }
                        index++;
                        for (int i = NUMBER_OF_BITS - 1; i >= 0; i--) {
                            bites_vector[index] = bites_vector[index] + (((run_length >> i) & 1)<< i);
                        }
                    }
                    index++;
                    first_block = chunk[x][y][z];
                    run_length = 1;
                }
            }
        }
    }

    if (run_length < MAX_SIMPLE_RUN_LENGTH) {
        bites_vector[index] = first_block << MATERIAL_BITS;
        bites_vector[index] = bites_vector[index] + run_length;
    } else {
        bites_vector[index] = first_block << MATERIAL_BITS;
        bites_vector[index] = bites_vector[index] + MAX_SIMPLE_RUN_LENGTH;
        for (int i = POSITIONS_OF_BITS; i >= NUMBER_OF_BITS; i--) {
            int a = i % NUMBER_OF_BITS;
            bites_vector[index] = bites_vector[index] + (((run_length >> i) & 1)<< a);
        }
        index++;
        for (int i = NUMBER_OF_BITS - 1; i >= 0; i--) {
            bites_vector[index] = bites_vector[index] + (((run_length >> i) & 1) << i);
        }
    }
    index++;

    *length = index;

    return bites_vector;
}

char*** chunk_decode(
    unsigned char* code, int width, int height, int depth) {
    char*** chunk = malloc(width * sizeof *chunk);
    for (int x = 0; x < width; x++) {
        chunk[x] = malloc(height * sizeof **chunk);
        for (int y = height-1; y >= 0; y--) {
            chunk[x][y] = malloc(depth * sizeof ***chunk);
        }
    }

    int run_length = 0, index = 0;
    char block = (char)(code[index] >> MATERIAL_BITS);
    if ((1 << (MATERIAL_BITS - 1)) & code[index]) {
        run_length = code[index] - ((code[index] >> (MATERIAL_BITS - 1)) << (MATERIAL_BITS - 1));
        run_length = (run_length << NUMBER_OF_BITS);
        index++;
        run_length = run_length + code[index];
    } else {
        run_length = code[index] - ((code[index] >> (MATERIAL_BITS - 1)) << (MATERIAL_BITS - 1));
    }
    for (int y = 0; y < height; y++) {
        for (int z = 0; z < depth; z++) {
            for (int x = 0; x < width; x++) {
                if (run_length > 0) {
                    chunk[x][y][z] = block;
                    run_length--;
                } else {
                    index++;

                    block = (char)(code[index] >> MATERIAL_BITS);
                    chunk[x][y][z] = block;

                    if ((1 << (MATERIAL_BITS - 1)) & code[index]) {
                        run_length = code[index] - ((code[index] >> (MATERIAL_BITS - 1)) << (MATERIAL_BITS - 1));
                        run_length = (run_length << NUMBER_OF_BITS);
                        index++;
                        run_length = run_length + code[index];
                    } else {
                        run_length = code[index] - ((code[index] >> (MATERIAL_BITS - 1)) << (MATERIAL_BITS - 1));
                    }

                    run_length--;
                }
            }
        }
    }
    return chunk;
}
