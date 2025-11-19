#ifndef CHUNK_H
#define CHUNK_H

#define BLOCK_AIR       0
#define BLOCK_GRASS     1
#define BLOCK_WOOD      2
#define BLOCK_STONE     3

#define BLOCK_MAGIC 5
#define BLOCK_MAGIC_GRASS 6
#define BLOCK_MAGIC_WOOD 7
#define BLOCK_MAGIC_STONE 8

#define MAX_DROP_LENGTH 100

#define MAX_RUN_LENGTH 4095
#define MAX_SIMPLE_RUN_LENGTH 32
#define MATERIAL_BITS 6
#define NUMBER_OF_BITS 8
#define POSITIONS_OF_BITS 12

// Partea A

char*** chunk_place_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block);

char*** chunk_fill_cuboid(
    char*** chunk, int width, int height, int depth,
    int x0, int y0, int z0, int x1, int y1, int z1, char block);

char*** chunk_fill_sphere(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, double radius, char block);

// Partea B

char*** validation_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char target_block);

char*** transform_chunk(
    char*** chunk, int width, int height, int depth,
    char old_block, char new_block);

int transform_and_check_neighbour_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block);

int transform_and_check_near_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block);

char*** chunk_shell(
    char*** chunk, int width, int height, int depth,
    char target_block, char shell_block);

char*** chunk_fill_xz(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block);

char*** chunk_fill(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block);

// Partea C

int max_chunk_height(
    char*** chunk, int width, int height, int depth);

int max_drop(
    char*** chunk, int width, int height, int depth);

char*** chunk_move(
    char*** chunk, int width, int height, int depth, int* ok);

char*** chunk_rotate_y(
    char*** chunk, int width, int height, int depth);

char*** chunk_apply_gravity(
    char*** chunk, int width, int height, int depth, int* new_height);

// Partea D

unsigned char* chunk_encode(
    char*** chunk, int width, int height, int depth,
    int* length);

char*** chunk_decode(
    unsigned char* code, int width, int height, int depth);
    
#endif  // CHUNK_H
