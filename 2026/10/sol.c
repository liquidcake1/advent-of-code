#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

long long unsigned int solve_part1(char *input, size_t line_length, size_t line_count);
long long unsigned int robot_search(size_t robot_pos, char *input, size_t line_length, size_t line_count);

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
	while(bytes_read = getline(&line, &bufsize, f)) {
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
	while(qpos < qend) {
		robot_pos = queue[qpos++];
		input[robot_pos] = 'E';
		if (qpos > next_length) {
			minlength++;
			next_length = qend;
		}
		printf("%i\n%s\n", minlength, input);
		// look at 4 cells around robot.
		// Explore into any dot.
		for(int mul = 1; mul < line_length + 1; mul += line_length - 1) {
			for(int i = -1; i < 2; i += 2) {
				size_t new = robot_pos + mul * i;
				if (input[new] == '.') {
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
