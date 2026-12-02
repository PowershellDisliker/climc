#include <common.h>
#include <game.h>

#include <stdlib.h>
#include <time.h>


// --- MINEFIELD ---
// Helpers
void _placeMines(const MineField*, uint32_t);

GameResponse _toggleFlag(MineField*);
GameResponse _explore(MineField*);

uint8_t _countUsedFlags(const MineField*);
GameResponse _checkForWin(const MineField*);

void _exploreSurroundingSquares(const MineField*, const Coordinate);


// Memory
MineField* createMineField(const uint8_t width, const uint8_t height, const float mineDensity) {
    srand(time(NULL));

    const uint32_t area = width * height;

    MineField* newMineField = malloc(sizeof(*newMineField));

    newMineField->width = width;
    newMineField->height = height;
    newMineField->selectedSquare = (Coordinate) {.row=0, .col=0};
    newMineField->mineDensity = mineDensity;
    newMineField->totalMines = (uint32_t) (area * mineDensity);

    newMineField->fieldStates = malloc(sizeof(*newMineField->fieldStates) * area);

    for (int i = 0; i < area; ++i) {
        newMineField->fieldStates[i] = UNEXPLORED;
    }

    _placeMines(newMineField, newMineField->totalMines);

    return newMineField;
}


void destroyMinefield(MineField* field) {
    free(field->fieldStates);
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
    
    const MineSquareState squareState = minefield->fieldStates[index];
    
    if (squareState == EXPLORED || squareState == HAS_MINE_MARKED || squareState == NO_MINE_MARKED) {
        return moveFailure;
    }
    
    if (squareState == HAS_MINE) {
        return hitMine;
    }
    
    minefield->fieldStates[index] = EXPLORED;
    
    if (countSurroundingMines(minefield, coordinate) == 0) {
        _exploreSurroundingSquares(minefield, coordinate);
    }
    
    return _checkForWin(minefield);
}

// Helpers
void _placeMines(const MineField* minefield, uint32_t mineCount) {
    for (uint32_t i = 0; i < mineCount; ++i) {
        MineSquareState state = HAS_MINE;
        uint16_t row, col;

        while (state == HAS_MINE) {
            row = ((float) rand() / (float) RAND_MAX) * minefield->height;
            col = ((float) rand() / (float) RAND_MAX) * minefield->width;

            state = minefield->fieldStates[coordinateToIndex(minefield, (Coordinate) {.row=row, .col=col})];
        }

        minefield->fieldStates[coordinateToIndex(minefield, (Coordinate) {.row=row, .col=col})] = HAS_MINE;
    }
}


GameResponse _toggleFlag(MineField* minefield) {
    const Coordinate coordinate = minefield->selectedSquare;
    const uint32_t index = coordinateToIndex(minefield, coordinate);
    const MineSquareState squareState = minefield->fieldStates[index];
    
    switch (squareState) {
        case UNEXPLORED:
        minefield->fieldStates[index] = NO_MINE_MARKED;
            break;

        case HAS_MINE:
            minefield->fieldStates[index] = HAS_MINE_MARKED;
            break;
    
        case NO_MINE_MARKED:
            minefield->fieldStates[index] = UNEXPLORED;
            break;

        case HAS_MINE_MARKED:
            minefield->fieldStates[index] = HAS_MINE;
            break;

        default:
            break;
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
        const MineSquareState squareState = minefield->fieldStates[i];

        if (squareState == UNEXPLORED || squareState == HAS_MINE || squareState == NO_MINE_MARKED) {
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

        const MineSquareState squareState = minefield->fieldStates[index];

        if (squareState == EXPLORED) {
            continue;
        }
        
        minefield->fieldStates[index] = EXPLORED;

        if (countSurroundingMines(minefield, newCoordinate) == 0) {
            _exploreSurroundingSquares(minefield, newCoordinate);
        }
    }
}
