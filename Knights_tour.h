#ifndef KNIGHTS_TOUR_H
#define KNIGHTS_TOUR_H

#include <stdbool.h>
#include <stddef.h>

// Brætstørrelse (standard 8×8)
#ifndef SIZE
#define SIZE 8
#endif

// Antal mulige træk
#define MOVE_COUNT 8

// Flytning for springer i x- og y-retning
extern const int MOVES_X[MOVE_COUNT];
extern const int MOVES_Y[MOVE_COUNT];

// Type til at repræsentere et felt på brættet
typedef unsigned short cell_t;


// Tjekker om et træk er muligt
bool move_is_possible(size_t move_id,
                      size_t x, size_t y,
                      size_t size,
                      cell_t visited[size][size]);

// Udfører en grådig tur startende fra (start_x, start_y) og returnerer antallet af felter
unsigned int tour_greedy(size_t start_x, size_t start_y, size_t size);

// Udskriver statistik for grådige ture startende fra alle felter
void greedy_tour_from_each_square(size_t size);

// Udskriver brættet
void print_board(size_t size, cell_t board[size][size]);

#endif
