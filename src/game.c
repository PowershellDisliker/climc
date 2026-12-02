#include <common.h>
#include <game.h>

#include <stdlib.h>
#include <time.h>


// --- MINEFIELD ---
// Helpers
void _placeMines(const MineField*, uint32_t);
void _countSurroundingMines(const MineField*);

GameResponse _toggleFlag(MineField*);
GameResponse _explore(MineField*);

GameResponse _checkForWin(const MineField*);

void _exploreSurroundingSquares(const MineField*, const Coordinate);

/*
Bit
 0 <- Explored
 1 <- Has Mine
 2 <- Has Flag
 3 <- Surrounding Mine Count (Bit 0)
 4 <- Surrounding Mine Count (Bit 1)
 5 <- Surrounding Mine Count (Bit 2)
 6 <- Surrounding Mine Count (Bit 3)
 7 <- Unused
*/

void __setExplored(uint8_t*);
void __setMine(uint8_t*);
void __toggleFlag(uint8_t*);

void __setSurroundingMines(uint8_t*, uint8_t);


// Memory
MineField* createMineField(const uint8_t width, const uint8_t height, const float mineDensity) {
    srand(time(NULL));

    const uint32_t area = width * height;

    MineField* newMineField = malloc(sizeof(*newMineField));

    newMineField->width = width;
    newMineField->height = height;
    newMineField->selectedSquare = (Coordinate) {.row=height >> 1, .col=width >> 1};
    newMineField->mineDensity = mineDensity;
    newMineField->totalMines = (uint32_t) (area * mineDensity);

    newMineField->cellData = calloc(area, sizeof(*newMineField->cellData));

    _placeMines(newMineField, newMineField->totalMines);
    _countSurroundingMines(newMineField);

    return newMineField;
}


void destroyMinefield(MineField* field) {
    free(field->cellData);
    free(field);
}


// Logic
GameResponse performAction(MineField* minefield, UserInput input) {
    const Coordinate current = minefield->selectedSquare;
    
    switch (input) {
        case UP:
        if (current.row == 0) {
            minefield->selectedSquare = (Coordinate) {.row=minefield->height - 1, .col=current.col};
            break;
        }
        
        minefield->selectedSquare = (Coordinate) {.row=current.row - 1, .col=current.col};
        break;
        
        case DOWN:
        if (current.row == minefield->height - 1) {
            minefield->selectedSquare = (Coordinate) {.row=0, .col=current.col};
            break;
        }
        
        minefield->selectedSquare = (Coordinate) {.row=current.row + 1, .col=current.col};
        break;
        
        case LEFT:
        if (current.col == 0) {
            minefield->selectedSquare = (Coordinate) {.row=current.row, .col=minefield->width - 1};
            break;
        }
        
        minefield->selectedSquare = (Coordinate) {.row=current.row, .col=current.col - 1};
        break;
        
        case RIGHT:
        if (current.col == minefield->width - 1) {
            minefield->selectedSquare = (Coordinate) {.row=current.row, .col=0};
            break;
        }
        
        minefield->selectedSquare = (Coordinate) {.row=current.row, .col=current.col + 1};
        break;
        
        case TOGGLE_FLAG:
        return _toggleFlag(minefield);
        
        case EXPLORE:
        return _explore(minefield);
        
        case QUIT:
        return (GameResponse) {
            .gameOver=true,
            .gameWon=false,
            .moveSuccess=false,
        };
    }
    
    return (GameResponse) {
        .gameOver=false,
        .gameWon=false,
        .moveSuccess=true,
    };
}


GameResponse _explore(MineField* minefield) {
    const Coordinate coordinate = minefield->selectedSquare;
    const uint32_t index = coordinateToIndex(minefield, coordinate);
    
    const GameResponse moveFailure = (GameResponse) {
        .gameOver=false,
        .gameWon=false,
        .moveSuccess=false,
    };
    
    const GameResponse moveSuccess = (GameResponse) {
        .gameOver=false,
        .gameWon=false,
        .moveSuccess=true,
    };
    
    const GameResponse hitMine = (GameResponse) {
        .gameOver=true,
        .gameWon=false,
        .moveSuccess=true,
    };
    
    const GameResponse clearedField = (GameResponse) {
        .gameOver=true,
        .gameWon=true,
        .moveSuccess=true,
    };
    
    if (!coordinateInBounds(minefield, coordinate)) {
        return moveFailure;
    }
    
    uint8_t* currentSquareAddress = &minefield->cellData[index];
    
    if (__hasBeenExplored(currentSquareAddress) || __hasFlag(currentSquareAddress)) {
        return moveFailure;
    }
    
    if (__hasMine(currentSquareAddress)) {
        return hitMine;
    }
    
    __setExplored(currentSquareAddress);
    
    if (__getSurroundingMines(currentSquareAddress) == 0) {
        _exploreSurroundingSquares(minefield, coordinate);
    }
    
    return _checkForWin(minefield);
}

// Helpers
void _placeMines(const MineField* minefield, uint32_t mineCount) {
    const uint32_t area = minefield->width * minefield->height;

    for (uint32_t i = 0; i < mineCount; ++i) {
        uint32_t index = ((float) rand() / (float) RAND_MAX) * area;

        while (__hasMine(&minefield->cellData[index])) {
            index = ((float) rand() / (float) RAND_MAX) * area;
        }

        __setMine(&minefield->cellData[index]);
    }
}


GameResponse _toggleFlag(MineField* minefield) {
    const Coordinate coordinate = minefield->selectedSquare;
    const uint32_t index = coordinateToIndex(minefield, coordinate);
    uint8_t* state = &minefield->cellData[index];

    if (!__hasBeenExplored(state)) {
        __toggleFlag(state);
    }
    
    return _checkForWin(minefield);
}


// Helpers
GameResponse _checkForWin(const MineField* minefield) {
    const GameResponse winResponse = (GameResponse) {
        .gameOver=true,
        .gameWon=true,
        .moveSuccess=true,
    };

    const GameResponse inertResponse = (GameResponse) {
        .gameOver=false,
        .gameWon=false,
        .moveSuccess=true,
    };
    
    for (int i = 0; i < minefield->width * minefield->height; ++i) {
        const uint8_t* state = &minefield->cellData[i];

        if ((!__hasMine(state) && !__hasBeenExplored(state)) || (__hasMine(state) && !__hasFlag(state))) {
            return inertResponse;
        }
    }

    return winResponse;
}


void _exploreSurroundingSquares(const MineField* minefield, const Coordinate coordinate) {
    if (!coordinateInBounds(minefield, coordinate)) {
        return;
    }

    const int directions[8][2] = {
        {0, 1},
        {-1, 1},
        {-1,0},
        {-1, -1},
        {0, -1},
        {1, -1},
        {1, 0},
        {1, 1},
    };

    for (int i = 0; i < 8; ++i) {
        const int* currentDirection = directions[i];

        const Coordinate newCoordinate = (Coordinate) {
            .row=coordinate.row + currentDirection[0],
            .col=coordinate.col + currentDirection[1],
        };

        if (!coordinateInBounds(minefield, newCoordinate)) {
            continue;
        }

        const uint32_t index = coordinateToIndex(minefield, newCoordinate);

        uint8_t* state = &minefield->cellData[index];

        if (__hasBeenExplored(state)) {
            continue;
        }
        
        __setExplored(state);

        if (__getSurroundingMines(state) == 0) {
            _exploreSurroundingSquares(minefield, newCoordinate);
        }
    }
}


void _countSurroundingMines(const MineField* minefield) {
    const int directions[3] = {-1, 0, 1};

    for (uint32_t index = 0; index < minefield->height * minefield->width; ++index) {
        uint8_t totalMines = 0;

        for (uint8_t rowNumber = 0; rowNumber < 3; ++rowNumber) {
            for (uint8_t colNumber = 0; colNumber < 3; ++colNumber) {
                const int rowOffset = directions[rowNumber];
                const int colOffset = directions[colNumber];

                Coordinate coordinate = indexToCoordinate(minefield, index);
    
                const int newRow = coordinate.row + rowOffset;
                const int newCol = coordinate.col + colOffset;
    
                Coordinate newCoordinate = (Coordinate) {
                    .row=newRow,
                    .col=newCol,
                };
    
                if (coordinateInBounds(minefield, newCoordinate)) {
                    uint8_t* state = &minefield->cellData[coordinateToIndex(minefield, newCoordinate)];
    
                    if (__hasMine(state)) {
                        totalMines++;
                    }
                }
            }
        }

        __setSurroundingMines(&minefield->cellData[index], totalMines);
    }
}


void __setExplored(uint8_t* square) {
    *square |= 0x01;
}


void __setMine(uint8_t* square) {
    *square |= 0x02;
}


void __toggleFlag(uint8_t* square) {
    *square ^= 0x04;
}


void __setSurroundingMines(uint8_t* square, uint8_t mineCount) {
    mineCount = ((mineCount & 0x0F) << 3) & 0x78;
    *square &= ~0x78;
    *square |= mineCount;
}