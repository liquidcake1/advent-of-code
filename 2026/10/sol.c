#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

long long unsigned int solve_part1(char *input, size_t line_length, size_t line_count);
long long unsigned int robot_search(size_t robot_pos, char *input, size_t line_length, size_t line_count);
struct hash_table;
void hash_add(struct hash_table *table, size_t val);
int hash_contains(struct hash_table *table, size_t val);
struct hash_table *hash_new();
void hash_destroy(struct hash_table *);

int main(int argc, char **argv){
	if (argc < 2) {
		fprintf(stderr, "no filename\n");
		return 1;
	}
	FILE *f = fopen(argv[1], "r");
	if (f == NULL) {
		fprintf(stderr, "file no existy\n");
		return 1;
	}
	char *line = NULL;
	size_t bufsize;
	ssize_t line_length = 0;
	ssize_t bytes_read;
	size_t input_size = 1000;
	char *input = malloc(input_size);
	size_t line_count = 0;
	long long unsigned int part1 = 1;
	while((bytes_read = getline(&line, &bufsize, f))) {
		if (bytes_read <= 1) {
			part1 *= solve_part1(input, line_length, line_count);
			line_length = 0;
			line_count = 0;
			if (bytes_read == -1) {
				break;
			} else {
				continue;
			}
		} else if (line_length == 0) {
			line_length = bytes_read;
		} else if (line_length != bytes_read) {
			fprintf(stderr, "line length changed...\n");
			return 1;
		}
		while ((line_count + 1) * bytes_read + 1 > input_size) {
			input_size *= 2;
			input = realloc(input, input_size);
			if (input == NULL) {
				fprintf(stderr, "allocation failed\n");
				return 1;
			}
		}
		memcpy(input + line_count++ * bytes_read, line, bytes_read + 1);
		fflush(stdout);
	}
	printf("Part 1: %llu\n", part1);
}

long long unsigned int solve_part1(char *input, size_t line_length, size_t line_count) {
	char *input_copy = malloc(line_length * line_count);
	memcpy(input_copy, input, line_length * line_count);
	if (input_copy == NULL) {
		fprintf(stderr, "Allocation failure!\n");
		exit(1);
	}
	size_t robot_pos = 0;
	long long unsigned int ans = 0;
	while(input[robot_pos] != '\0') {
		if (input[robot_pos] == '@') {
			ans += robot_search(robot_pos, input_copy, line_length, line_count);
		}
		robot_pos++;
	}
	free(input_copy);
	return ans;
}

long long unsigned int robot_search(size_t robot_pos, char *input, size_t line_length, size_t line_count) {
	size_t *queue = malloc(line_length * line_count * sizeof(size_t));
	size_t minlength = 0;    // answer
	size_t next_length = 1;  // after this many, minlength increases
	size_t qend = 1;
	size_t qpos = 0;
	queue[0] = robot_pos;
	if (queue == NULL) {
		fprintf(stderr, "Allocation failed.\n");
		exit(1);
	}
	struct hash_table *t = hash_new();
	while(qpos < qend) {
		robot_pos = queue[qpos++];
		hash_add(t, robot_pos);
		if (qpos > next_length) {
			minlength++;
			next_length = qend;
		}
		printf("%lu\n%s\n", minlength, input);
		// look at 4 cells around robot.
		// Explore into any dot.
		for(int mul = 1; mul < line_length + 1; mul += line_length - 1) {
			for(int i = -1; i < 2; i += 2) {
				size_t new = robot_pos + mul * i;
				if (input[new] == '.' && !hash_contains(t, new)) {
					queue[qend++] = new;
				} else if (input[new] == 'S') {
					return minlength + 1;
				}
				/*
				size_t row = new / line_length;
				size_t col = new % line_length;
				printf("row=%i, col=%i\n", row, col);
				*/
			}
		}
	}
	fprintf(stderr, "NO EXIT\n");
	exit(1);
}

///
/// HASH
///

struct hash_table {
	size_t *entries;
	size_t len;
	size_t size;
};

size_t hash(struct hash_table* t, size_t val) {
	return val % t->size;
}

struct hash_table *hash_new() {
	struct hash_table* t = malloc(sizeof(struct hash_table));
	if (t == NULL) {
		fprintf(stderr, "Allocation failed!\n");
		exit(1);
	}
	t->size = 10;
	t->len = 0;
	t->entries = calloc(t->size, sizeof(size_t));
	if (t->entries == NULL) {
		fprintf(stderr, "Allocation failed!\n");
		exit(1);
	}
	return t;
}

void hash_destroy(struct hash_table *t) {
	free(t->entries);
	free(t);
}

void hash_realloc(struct hash_table *t) {
	size_t old_size = t->size;
	size_t *old_entries = t->entries;
	t->size *= 2;
	t->entries = calloc(t->size, sizeof(size_t));
	if (t->entries == NULL) {
		fprintf(stderr, "Allocation failed!\n");
		exit(1);
	}
	for(int i=0; i<old_size; i++) {
		if (old_entries[i] != 0) {
			hash_add(t, old_entries[i]);
		}
	}
	free(old_entries);
}

size_t hash_insert_pos(struct hash_table *table, size_t val) {
	size_t h = hash(table, val);
	while(table->entries[h] && table->entries[h] != val) {
	       h++;
	       if (h > table->size) {
		       h = 0;
	       }
	}
	return h;
}

void hash_add(struct hash_table *table, size_t val) {
	size_t h = hash_insert_pos(table, val);
	if (table->entries[h] != val) {
		table->entries[h] = val;
		table->len++;
	}
	if (table->len * 3 > table->size) {
		hash_realloc(table);
	}
}

int hash_contains(struct hash_table *table, size_t val) {
	size_t h = hash_insert_pos(table, val);
	return table->entries[h] != 0;
}
