#include "knights_tour.h"
#include <stdio.h>
#include <string.h>

// De mulige træk for springeren
const int MOVES_X[MOVE_COUNT] = {  2,  1, -1, -2, -2, -1,  1,  2 };
const int MOVES_Y[MOVE_COUNT] = {  1,  2,  2,  1, -1, -2, -2, -1 };

// Tjekker om (x,y) er inden for brættets grænser og om feltet er besøgt før
static inline bool inside(size_t x, size_t y, size_t size) {
    return x < size && y < size;
}

bool move_is_possible(size_t move_id,
                      size_t x, size_t y,
                      size_t size,
                      cell_t visited[size][size])
{
    int nx = (int)x + MOVES_X[move_id];
    int ny = (int)y + MOVES_Y[move_id];

    if (nx < 0 || ny < 0) return false;
    size_t ux = (size_t)nx, uy = (size_t)ny;
    if (!inside(ux, uy, size)) return false;
    return visited[uy][ux] == 0;
}

// Vælger den første mulige flytning (greedy)
unsigned int tour_greedy(size_t start_x, size_t start_y, size_t size)
{
    cell_t visited[size][size];
    memset(visited, 0, sizeof(visited));

    size_t x = start_x, y = start_y;
    unsigned int step = 1;
    visited[y][x] = step;

    while (1) {
        bool moved = false;
        for (size_t m = 0; m < MOVE_COUNT; ++m) {
            if (move_is_possible(m, x, y, size, visited)) {
                x = (size_t)((int)x + MOVES_X[m]);
                y = (size_t)((int)y + MOVES_Y[m]);
                visited[y][x] = ++step;
                moved = true;
                break;     
            }
        }
        if (!moved) break;  
    }

    return step;
}

void greedy_tour_from_each_square(size_t size)
{
    printf("Greedy:\n");
    for (size_t y = 0; y < size; ++y) {
        for (size_t x = 0; x < size; ++x) {
            unsigned int len = tour_greedy(x, y, size);

            printf("%2u ", len);
        }
        putchar('\n');
    }
}

void print_board(size_t size, cell_t board[size][size])
{
    for (size_t y = 0; y < size; ++y) {
        for (size_t x = 0; x < size; ++x) {
            printf("%3hu ", board[y][x]);
        }
        putchar('\n');
    }
}
