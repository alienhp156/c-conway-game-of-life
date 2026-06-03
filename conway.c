#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define GRID_WIDTH 140
#define GRID_HEIGHT 70
#define GRID_AREA (GRID_WIDTH * GRID_HEIGHT)

#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) > (b)) ? (b) : (a))
#define index_of(a, b) ((a) * GRID_WIDTH + (b))
#define neighbor_of_alive(index) (neighbor_of(index, 1))
#define neighbor_of_dead(index) (neighbor_of(index, 0))

static int alive[GRID_AREA];
static int dead[GRID_AREA];
static int next[GRID_AREA];

static int alive_len = 0;
static int dead_len = 0;
static int next_len = 0;

static long iteration = 0;

int c_find(int *arr, int *len, int data);
int c_add(int *arr, int *len, int data);
void grid_print();
int neighbor_of(int grid_index, int is_alive);
int true_mod(int a, int b);
int index_of_wrap(int r, int c);

int main(void) {
	int i, n;

	srand(time(NULL));

	while (++iteration) {
		for (i = 0; i < 15; i++)
			c_add(alive, &alive_len, index_of_wrap(rand() % 6 - 3, rand() % 6 - 3));


		for (i = 0; i < alive_len; i++) {
			if ((n = neighbor_of_alive(alive[i])), n >= 2 && n <= 3)
				c_add(next, &next_len, alive[i]);
		}

		for (i = 0; i < dead_len; i++) {
			if ((n = neighbor_of_dead(dead[i])), n == 3)
				c_add(next, &next_len, dead[i]);
		}

		grid_print();
		memcpy(alive, next, next_len * sizeof(int));
		alive_len = next_len;
		next_len = dead_len = 0;

		usleep(100000);
	}

	return 0;
}

int c_find(int *arr, int *len, int data) {
	int i;
	for (i = 0; i < *len; i++) {
		if (arr[i] == data)
			return i;
	}
	return -1;
}

int c_add(int *arr, int *len, int data) {
	int i = c_find(arr, len, data);
	if (i == -1) {
		arr[(*len)++] = data;
		return 1;
	}
	return 0;
}

int true_mod(int a, int b) {
	int r = a % b;
	return (r < 0) ? r + b : r;
}

int index_of_wrap(int r, int c) {
	r = true_mod(r, GRID_HEIGHT);
	c = true_mod(c, GRID_WIDTH);

	return index_of(r, c);
}

void grid_print() {
    int i, j, pos = 0;
    char buf[GRID_AREA + GRID_HEIGHT + 1]; // cells + newlines + null

    int grid[GRID_AREA] = {0};
    for (i = 0; i < alive_len; i++) {
        grid[alive[i]] = 1;
    }

    for (i = 0; i < GRID_HEIGHT; i++) {
        for (j = 0; j < GRID_WIDTH; j++) {
            buf[pos++] = (grid[index_of(i, j)] == 1) ? '@' : ' ';
        }
        buf[pos++] = '\n';
    }
    buf[pos] = '\0';

    printf("\033[H%s\nAlive: %d Dead: %d Next: %d Generation: %ld----------\n", buf, alive_len, dead_len, next_len, iteration);   // move cursor home, print everything at once
    fflush(stdout);
}

int neighbor_of(int grid_index, int is_alive) {
	int i, j, r, c, n_grid_index, arr_index, n;

	n = 0;
	r = (int)(grid_index / GRID_WIDTH);
	c = grid_index % GRID_WIDTH;

	for (i = r - 1; i <= r + 1; i++) {
		for (j = c - 1; j <= c + 1; j++) {
			if (i == r && j == c)
				continue;

			n_grid_index = index_of_wrap(i, j);
			arr_index = c_find(alive, &alive_len, n_grid_index);
			if (arr_index != -1) {
				n++;
			} else if (is_alive) {
				c_add(dead, &dead_len, n_grid_index);
			
			}
		}
	}

	return n;
}
