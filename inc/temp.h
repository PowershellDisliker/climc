#include <stdint.h>
#include <stdbool.h>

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

bool _getExplored(const uint8_t*);
void _setExplored(uint8_t*);
bool _getHasMine(const uint8_t*);
void _setMine(uint8_t*);
bool _hasFlag(const uint8_t*);
void _toggleFlag(uint8_t*);

uint8_t _getSurroundingMines(const uint8_t*);
void _setSurroundingMines(uint8_t*, uint8_t);


bool _getExplored(const uint8_t* square) {
    return (0x01 & *square) > 0;
}

void _setExplored(uint8_t* square) {
    *square = *square | 0x01;
}

bool _getHasMine(const uint8_t* square) {
    return (0x02 & *square) > 0;
}

void _setMine(uint8_t* square) {
    *square = *square | 0x02;
}

bool _hasFlag(const uint8_t* square) {
    return (0x04 & *square) > 0;
}

void _toggleFlag(uint8_t* square) {
    *square = *square ^ 0x04;
}

uint8_t _getSurroundingMines(const uint8_t* square) {
    return (0x78 & *square) >> 3;
}

void _setSurroundingMines(uint8_t* square, uint8_t mineCount) {
    mineCount = ((mineCount & 0x0F) << 3) & 0x78;

    *square &= ~0x78;

    *square |= mineCount;
}
