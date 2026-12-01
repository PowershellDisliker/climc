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

uint8_t countSurroundingMines(const MineField* minefield, const Coordinate coordinate) {
    const int directions[3] = {-1, 0, 1};

    uint8_t totalMines = 0;

    for (int rowNumber = 0; rowNumber < 3; ++rowNumber) {
        for (int colNumber = 0; colNumber < 3; ++colNumber) {
            const int rowOffset = directions[rowNumber];
            const int colOffset = directions[colNumber];

            const int newRow = coordinate.row + rowOffset;
            const int newCol = coordinate.col + colOffset;

            Coordinate newCoordinate = (Coordinate) {
                .row=newRow,
                .col=newCol,
            };

            if (coordinateInBounds(minefield, newCoordinate)) {
                const MineSquareState squareState = minefield->fieldStates[coordinateToIndex(minefield, newCoordinate)];

                if (squareState == HAS_MINE || squareState == HAS_MINE_MARKED) {
                    totalMines++;
                }
            }
        }
    }

    return totalMines;
}

bool coordinateInBounds(const MineField* minefield, const Coordinate coordinate) {
    return coordinate.row >= 0 && coordinate.row < minefield->height && coordinate.col >= 0 && coordinate.col < minefield->width;
}
