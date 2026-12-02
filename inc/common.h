#pragma once

#include <stdint.h>
#include <stdbool.h>


typedef enum UserInput {
    UP,
    DOWN,
    LEFT,
    RIGHT,

    TOGGLE_FLAG,
    EXPLORE,

    QUIT,
} UserInput;


typedef struct Coordinate {
    uint8_t row;
    uint8_t col;
} Coordinate;


typedef struct MineField {
    uint8_t* cellData;
    float mineDensity;
    uint16_t totalMines;
    uint8_t width;
    uint8_t height;
    Coordinate selectedSquare;
} MineField;


uint32_t coordinateToIndex(const MineField*, const Coordinate);
Coordinate indexToCoordinate(const MineField*, const uint32_t);
bool coordinateInBounds(const MineField*, const Coordinate);

bool __hasBeenExplored(const uint8_t*);
bool __hasMine(const uint8_t*);
bool __hasFlag(const uint8_t*);
uint8_t __getSurroundingMines(const uint8_t*);