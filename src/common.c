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
