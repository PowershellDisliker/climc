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


typedef enum MineSquareState {
    UNEXPLORED,
    EXPLORED,
    HAS_MINE_MARKED,
    NO_MINE_MARKED,
    HAS_MINE,
} MineSquareState;


typedef struct Coordinate {
    uint8_t row;
    uint8_t col;
} Coordinate;


typedef struct MineField {
    MineSquareState* fieldStates;
    float mineDensity;
    uint16_t totalMines;
    uint8_t width;
    uint8_t height;
    Coordinate selectedSquare;
} MineField;


uint32_t coordinateToIndex(const MineField*, const Coordinate);
Coordinate indexToCoordinate(const MineField*, const uint32_t);
uint8_t countSurroundingMines(const MineField*, const Coordinate);
bool coordinateInBounds(const MineField*, const Coordinate);
