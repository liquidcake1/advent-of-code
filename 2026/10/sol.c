#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

// TODO this is super slow for part 2.
// Idea: Only pick directions which make at least one robot strictly closer to the goal.

#define LOCS __uint128_t

struct answers {
	long long unsigned int part1;
	long long unsigned int part2;
};

struct answers solve(char *input, size_t line_length, size_t line_count);
long long unsigned int robot_search(size_t *robot_list, size_t robot_count, char *input, size_t line_length, size_t line_count);
struct hash_table {
	LOCS *entries;
	size_t len;
	size_t size;
};

int hash_add(struct hash_table *table, LOCS val);
int hash_contains(struct hash_table *table, LOCS val);
struct hash_table *hash_new();
size_t hash(struct hash_table* t, LOCS val);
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
	long long unsigned int part2 = 1;
	while((bytes_read = getline(&line, &bufsize, f))) {
		if (bytes_read <= 1) {
			struct answers a = solve(input, line_length, line_count);
			part1 *= a.part1;
			part2 *= a.part2;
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
	printf("Part 2: %llu\n", part2);
	fflush(stdout);
}

struct answers solve(char *input, size_t line_length, size_t line_count) {
	char *input_copy = malloc(line_length * line_count);
	memcpy(input_copy, input, line_length * line_count);
	if (input_copy == NULL) {
		fprintf(stderr, "Allocation failure!\n");
		exit(1);
	}
	size_t robot_pos = 0;
	long long unsigned int part1 = 0;
	long long unsigned int part2 = 0;
	size_t *robot_list = malloc(line_length * line_count * sizeof(size_t));
	if (robot_list == NULL) {
		fprintf(stderr, "Allocation failure!\n");
		exit(1);
	}
	size_t robot_count = 0;
	while(input[robot_pos] != '\0') {
		if (input[robot_pos] == '@') {
			robot_list[robot_count++] = robot_pos;
			input_copy[robot_pos] = '.';
		}
		robot_pos++;
	}
	for(size_t i=0; i<robot_count; i++) {
		part1 += robot_search(&robot_list[i], 1, input_copy, line_length, line_count);
	}
	part2 = robot_search(robot_list, robot_count, input_copy, line_length, line_count);
	free(input_copy);
	struct answers ret = {part1, part2};
	return ret;
}

LOCS make_locs(size_t *robot_list, size_t robot_count, size_t block_size) {
	LOCS robots_pos = 0;
	LOCS MAX = -1;
	for(size_t i=0; i<robot_count; i++) {
		if (MAX / block_size < robots_pos) {
			fprintf(stderr, "OVERFLOW LOL\n");
			exit(1);
		}
		robots_pos *= block_size;
		robots_pos += robot_list[i];
	}
	return robots_pos;
}

long long unsigned int robot_search(size_t *robot_list, size_t robot_count, char *input, size_t line_length, size_t line_count) {
	// TODO: Heuristic needed: "solve" fully for one "robot" starting at S,
	// then refuse to queue if no robot makes forward progress on this
	// metric (ie. reduces distance)
	const size_t block_size = line_length * line_count;
	size_t qsize = line_length * line_count;
	LOCS *queue = malloc(qsize * sizeof(LOCS));
	long long unsigned int minlength = 0;    // answer
	size_t next_length = 1;  // after this many, minlength increases
	size_t qend = 1;
	size_t qpos = 0;
	LOCS robots_pos = 0;
	queue[0] = make_locs(robot_list, robot_count, block_size);
	if (queue == NULL) {
		fprintf(stderr, "Allocation failed.\n");
		exit(1);
	}
	struct hash_table *t = hash_new();
	hash_add(t, queue[0]);
	while(qpos < qend) {
		robots_pos = queue[qpos++ % qsize];
		if (qpos > next_length) {
			minlength++;
			next_length = qend;
		}
		/*char olds[robot_count];
		LOCS robots_pos_it = robots_pos;
		for(int r=0; r<robot_count; r++) {
			size_t robot_pos = robots_pos_it % block_size;
			olds[r] = input[robot_pos];
			input[robot_pos] = '@';
			robots_pos_it /= block_size;
		}
		//printf("%llu\n%s\n", minlength, input);
		robots_pos_it = robots_pos;
		for(int r=0; r<robot_count; r++) {
			size_t robot_pos = robots_pos_it % block_size;
			input[robot_pos] = olds[r];
			robots_pos_it /= block_size;
		}*/
		// look at 4 cells around robot.
		// Explore into any dot.
		for(int mul = 1; mul < line_length + 1; mul += line_length - 1) {
			for(int i = -1; i < 2; i += 2) {
				unsigned int s = 0;
				size_t robot_list_new[robot_count];
				LOCS robots_pos_it = robots_pos;
				for(ssize_t r=robot_count-1; r>=0; r--) {
					size_t robot_pos = robots_pos_it % block_size;
					size_t new = robot_pos + mul * i;
					if (input[new] == '#') {
						new = robot_pos;
					}
					if (input[new] == 'S') {
						s++;
					}
					robot_list_new[r] = new;
					robots_pos_it /= block_size;
					//size_t row = new / line_length;
					//size_t col = new % line_length;
					//printf("Robot %lu moves to %lu,%lu\n", r, row, col);
				}
				if (s == robot_count) {
					free(queue);
					hash_destroy(t);
					printf("Done! Min length is %llu\n", minlength + 1);
					fflush(stdout);
					return minlength + 1;
				}
				LOCS new = make_locs(robot_list_new, robot_count, block_size);
				if (hash_add(t, new)) {
					if (qend - qpos == qsize) {
						size_t old_qsize = qsize;
						qsize = old_qsize * 2;
						LOCS *old_queue = queue;
						queue = malloc(qsize * sizeof(LOCS));
						if (queue == NULL) {
							fprintf(stderr, "Allocation failed!\n");
							exit(1);
						}
						for(size_t o = qpos; o < qend; o++) {
							queue[o % qsize] = old_queue[o % old_qsize];
						}
						printf("Queue grows to %lu; hash is size %lu\n", qsize, t->len);
						fflush(stdout);
						free(old_queue);
					}
					queue[qend++ % qsize] = new;
					//printf("Hash is %lu\n", hash(t, new));
				}
			}
		}
	}
	fprintf(stderr, "NO EXIT\n");
	free(queue);
	hash_destroy(t);
	exit(1);
}

///
/// HASH
///

size_t hash(struct hash_table* t, LOCS val) {
	return (val * 10000099961) % t->size;
}

struct hash_table *hash_new() {
	struct hash_table* t = malloc(sizeof(struct hash_table));
	if (t == NULL) {
		fprintf(stderr, "Allocation failed!\n");
		exit(1);
	}
	t->size = 17;
	t->len = 0;
	t->entries = calloc(t->size, sizeof(LOCS));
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
	LOCS *old_entries = t->entries;
	t->size *= 2;
	t->entries = calloc(t->size, sizeof(LOCS));
	if (t->entries == NULL) {
		fprintf(stderr, "Allocation failed!\n");
		exit(1);
	}
	for(size_t i=0; i<old_size; i++) {
		if (old_entries[i] != 0) {
			hash_add(t, old_entries[i]);
		}
	}
	free(old_entries);
}

size_t hash_insert_pos(struct hash_table *table, LOCS val) {
	size_t h = hash(table, val);
	while(table->entries[h] && table->entries[h] != val) {
	       h++;
	       if (h > table->size) {
		       h = 0;
	       }
	}
	return h;
}

int hash_add(struct hash_table *table, LOCS val) {
	size_t h = hash_insert_pos(table, val);
	int ret = 0;
	if (table->entries[h] != val) {
		table->entries[h] = val;
		table->len++;
		ret = 1;
	}
	if (table->len * 3 > table->size) {
		hash_realloc(table);
	}
	return ret;
}

int hash_contains(struct hash_table *table, LOCS val) {
	size_t h = hash_insert_pos(table, val);
	return table->entries[h] != 0;
}
