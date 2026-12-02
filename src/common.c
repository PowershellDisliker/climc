#include <common.h>


uint32_t coordinateToIndex(const MineField* minefield, const Coordinate coordinate) {
    return (uint32_t) coordinate.row * (uint32_t) minefield->width + (uint32_t) coordinate.col;
}


Coordinate indexToCoordinate(const MineField* minefield, const uint32_t index) {
    return (Coordinate) {
        .row=index / minefield->width,
        .col=index % minefield->width,
    };
}


bool coordinateInBounds(const MineField* minefield, const Coordinate coordinate) {
    return coordinate.row >= 0 && coordinate.row < minefield->height && coordinate.col >= 0 && coordinate.col < minefield->width;
}


bool __hasBeenExplored(const uint8_t* square) {
    return (0x01 & *square) > 0;
}


bool __hasMine(const uint8_t* square) {
    return (0x02 & *square) > 0;
}


bool __hasFlag(const uint8_t* square) {
    return (0x04 & *square) > 0;
}


uint8_t __getSurroundingMines(const uint8_t* square) {
    return (0x78 & *square) >> 3;
}