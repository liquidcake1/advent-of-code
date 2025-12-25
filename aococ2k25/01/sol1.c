#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef enum Mark_TAG {
	oregano = 0, // begets hollyhock
	hollyhock = 1, // begets mistletoe
	mistletoe = 2
} Mark;

#define MARKS_COUNT 7
const int MAX_DEGREE = 2187; // 3**7
typedef struct runestone_TAG {
	// Mark marks[MARKS_COUNT]; // 0 is leftmost
	int degree;
} Runestone;

typedef enum sigil_TAG {
	aries, // ♈
	taurus, // ♉
	gemini, // ♊
	cancer, // ♋
	leo, // ♌
	virgo, // ♍
	heavens, // ^
	libra, // ♎
	scorpio, // ♏
	sagittarius, // ♐
	capricorn, // ♑
	aquarius, // ♒
	pisces, // ♓
	earth, // ⏚
	susan // ©
} Sigil;

char *sigil_names[] = {
	"aries (♈)",
	"taurus (♉)",
	"gemini (♊)",
	"cancer (♋)",
	"leo (♌)",
	"virgo (♍)",
	"heavens (^)",
	"libra (♎)",
	"scorpio (♏)",
	"sagittarius (♐)",
	"capricorn (♑)",
	"aquarius (♒)",
	"pisces (♓)",
	"earth (⏚)",
	"susan (©)"
};

typedef struct acolyte_TAG {
	Runestone runestone;
	Sigil sigil;
} Acolyte;


void progress_runestone(Runestone *stone) {
	printf("progress_runestone %i -> ", stone->degree);
	stone->degree = (stone->degree + 1) % MAX_DEGREE;
	printf("%i\n", stone->degree);
	/*int i = 0;
	while(i < MARKS_COUNT) {
		if (stone->marks[i] == mistletoe) {
			stone->marks[i] = oregano;
			i++;
		} else {
			stone->marks[i]++;
			break;
		}
	}*/
}

void regress_runestone(Runestone *stone) {
	printf("regress_runestone %i -> ", stone->degree);
	if (stone->degree == 0) {
		stone->degree = MAX_DEGREE - 1;
	} else {
		stone->degree--;
	}
	printf("%i\n", stone->degree);
	/*int i = 0;
	while(i < MARKS_COUNT) {
		if (stone->marks[i] == oregano) {
			stone->marks[i] = mistletoe;
			i++;
		} else {
			stone->marks[i]--;
			break;
		}
	}*/
}

void regress_runestone_n(Runestone *stone, int degree) {
	printf("regress_runestone %i by %i -> ", stone->degree, degree);
	stone->degree -= degree;
	if (stone->degree < 0) {
		stone->degree += MAX_DEGREE;
	}
	printf("%i\n", stone->degree);
}
int degree(Runestone *stone) {
	return stone->degree;
	/*
	int i = 0;
	int mul = 1;
	int ret = 0;
	for(int i=0, mul=1; i<MARKS_COUNT; i++, mul *= 3) {
		ret += mul * stone->marks[i];
	}
	return ret;*/
}

typedef enum bowl_type_TAG {
	wooden,
	stone
} BowlType;

#define RUNESTONE_MAX 100

typedef struct bowl_TAG {
	BowlType type;
	int runestone_count;
	Runestone stones[RUNESTONE_MAX];
} Bowl;

typedef struct rotating_altar_TAG {
	Bowl *west;
	Bowl *east;
} RotatingAltar;

typedef struct textile_bag_TAG {
	int runestone_count;
	Runestone stones[RUNESTONE_MAX];
} TextileBag;

typedef struct beveled_side_TAG {
	int runestone_count;
	Runestone stones[RUNESTONE_MAX];
} BeveledSide;

typedef struct brass_weighting_scale_TAG {
	BeveledSide sides[2];
} BrassWeightingScale;

typedef struct pentacle_TAG {
	Bowl bowl_at_point[5];
	int citrine_pos; // North = 0, Clockwise
} Pentacle;

void increment_citrine_ccw(Pentacle *pentacle) {
	if (pentacle->citrine_pos == 0) {
		pentacle->citrine_pos = 4;
	} else {
		pentacle->citrine_pos--;
	}
}

void increment_citrine_cw(Pentacle *pentacle) {
	if (pentacle->citrine_pos == 4) {
		pentacle->citrine_pos = 0;
	} else {
		pentacle->citrine_pos++;
	}
}

typedef struct citrine_TAG {
} Citrine;

void init_runestone(Runestone *runestone) {
	runestone->degree = 0;
	/*
	for(int i=0; i<MARKS_COUNT; i++) {
		runestone->marks[i] = oregano;
	}*/
}

void set_runestone(Runestone *runestone, int degree) {
	runestone->degree = degree % MAX_DEGREE;
}

void move_runestone(Runestone *src, Runestone *dst) {
	dst->degree = src->degree;
	src->degree = 0;
}

Runestone make_runestone(int degree) {
	Runestone runestone = {degree};
	return runestone;
}

Acolyte make_acolyte(Sigil sigil) {
	Acolyte ret;
	ret.sigil = sigil;
	init_runestone(&ret.runestone);
	return ret;
}

void balance_scale(BrassWeightingScale *scale) {
	if (scale->sides[0].runestone_count > scale->sides[1].runestone_count + 3) {
		scale->sides[0].runestone_count -= 4;
		printf("REBALANCE!!!\n");
	} else if (scale->sides[1].runestone_count > scale->sides[0].runestone_count + 3) {
		scale->sides[1].runestone_count -= 4;
		printf("REBALANCE!!!\n");
	}
}

int invert(int degree) {
	int new_degree = 0;
	for(int j=0; j<7; j++) {
		new_degree *= 3;
		new_degree += degree % 3;
		degree /= 3;
	}
	return new_degree;
}

int main(int argc, char **argv) {
	int basin_discarded_tuning_forks = 0;

	Bowl wooden_bowl = {wooden};
	wooden_bowl.runestone_count = 1;
	init_runestone(&wooden_bowl.stones[0]);
	Bowl stone_bowl = {stone};
	stone_bowl.runestone_count = 1;
	init_runestone(&stone_bowl.stones[0]);
	RotatingAltar altar = {&wooden_bowl, &stone_bowl};

	TextileBag bag_on_second_smallest_tree;
	bag_on_second_smallest_tree.runestone_count = 1;
	init_runestone(&bag_on_second_smallest_tree.stones[0]);

	BrassWeightingScale scale_near_altar;
	scale_near_altar.sides[0].runestone_count = 0;
	scale_near_altar.sides[1].runestone_count = 0;

	Pentacle chalk_circle;
	chalk_circle.bowl_at_point[0].type = wooden;
	chalk_circle.bowl_at_point[1].type = wooden;
	chalk_circle.bowl_at_point[2].type = wooden;
	chalk_circle.bowl_at_point[3].type = wooden;
	chalk_circle.bowl_at_point[4].type = wooden;
	chalk_circle.bowl_at_point[0].runestone_count = 1;
	init_runestone(&chalk_circle.bowl_at_point[0].stones[0]);
	chalk_circle.bowl_at_point[1].runestone_count = 1;
	init_runestone(&chalk_circle.bowl_at_point[1].stones[0]);
	chalk_circle.bowl_at_point[2].runestone_count = 1;
	init_runestone(&chalk_circle.bowl_at_point[2].stones[0]);
	chalk_circle.bowl_at_point[3].runestone_count = 1;
	init_runestone(&chalk_circle.bowl_at_point[3].stones[0]);
	chalk_circle.bowl_at_point[4].runestone_count = 1;
	init_runestone(&chalk_circle.bowl_at_point[4].stones[0]);
	chalk_circle.citrine_pos = 0;

	Acolyte *acolytes = calloc(1000000, sizeof(Acolyte));
	if (acolytes == NULL) {
		printf("!!!!\n");
		return 1;
	}
	FILE *input = fopen(argv[1], "r");
	if (input == NULL) {
		printf("Cannot open input\n"); return 1;
	}
	char sigils_str[9];
	if (fgets(sigils_str, 9, input) == NULL) {
		printf("Input has no sigils:\n"); return 1;
	} else if (strcmp(sigils_str, "sigils: ") != 0) {
		printf("Input begins '%s'\n", sigils_str); return 1;
	}
	int acolyte_count = 0;
	while(1) {
		int i = fgetc(input);
		if (i == EOF) {
			printf("EOF while reading sigils\n"); return 1;
		} else if (i == 0xc2) {
			i = fgetc(input);
			if (i != 0xa9) {
				printf("Invalid C symbol\n"); return 1;
			}
			acolytes[acolyte_count++] = make_acolyte(susan);
			printf("Read susan\n");
		} else if (i == 0xe2) {
			i = fgetc(input);
			if (i == 0x8f) {
				i = fgetc(input);
				if (i != 0x9a) {
					printf("Invalid earth symbol 0xe2 0x9a %x\n", i); return 1;
				}
				acolytes[acolyte_count++] = make_acolyte(earth);
				printf("Read earth\n");
			} else if (i == 0x99) {
				Sigil sigil;
				i = fgetc(input);
				if (i >= 0x88 && i <= 0x8d) {
					sigil = aries + i - 0x88;
				} else if (i >= 0x8e && i <= 0x93) {
					sigil = libra + i - 0x8e;
				} else {
					printf("Invalid zodiac symbol 0xe2 0x99 %x\n", i); return 1;
				}
				acolytes[acolyte_count++] = make_acolyte(sigil);
				printf("Read zodiac %s\n", sigil_names[acolytes[acolyte_count-1].sigil]);
			} else {
				printf("Invalid symbol 0xe2 %x\n", i); return 1;
			}
		} else if (i == '^') {
			acolytes[acolyte_count++] = make_acolyte(heavens);
			printf("Read heavens\n");
		} else if (i == '\n') {
			break;
		} else {
			printf("Invalid symbol %x\n", i); return 1;
		}
	}

	char runestones_str[13];
	if (fgets(runestones_str, 13, input) == NULL) {
		printf("Input has no sigils:\n"); return 1;
	} else if (strcmp(runestones_str, "runestones: ") != 0) {
		printf("Input begins '%s'\n", runestones_str); return 1;
	}

	int acolyte_idx = 0;
	for(int i=0; i<acolyte_count; i++) {
		int j;
		fscanf(input, "%i", &j);
		printf("Acolyte %i runestone %i\n", i, j);
		set_runestone(&acolytes[i].runestone, j);
		j = getc(input);
		if (j == ',') {
			continue;
		} else if (j == '\n') {
			break;
		} else {
			printf("Invalid runestone value\n"); return 1;
		}
	}

	fflush(stdout);
	acolyte_idx = 0;
	int run_count = 1;
	while (1) {
		printf("Loading acolyte %i\n", acolyte_idx);
		fflush(stdout);
		Sigil sigil = acolytes[acolyte_idx].sigil;
		int next_run_count = 1;
		for(int i=0; i<run_count; i++) {
			printf("State:\n");
			printf("  Altar west=%i east=%i\n", altar.west->stones[0].degree, altar.east->stones[0].degree);
			printf("  Bag %i\n", bag_on_second_smallest_tree.stones[0].degree);
			printf("  Pentacle citrine_pos=%i", chalk_circle.citrine_pos);
			for(int i=0; i<5; i++) {
				printf(" point%i=%i", i, chalk_circle.bowl_at_point[i].stones[0].degree);
			}
			printf("\n");
			printf("  Scales left=");
			for(int i=0; i<scale_near_altar.sides[0].runestone_count; i++) {
				printf(" %i", scale_near_altar.sides[0].stones[i].degree);
			}
			printf(" right=");
			for(int i=0; i<scale_near_altar.sides[1].runestone_count; i++) {
				printf(" %i", scale_near_altar.sides[1].stones[i].degree);
			}
			printf("\n  Tuning forks: %i\n\n", basin_discarded_tuning_forks);
			printf("Running sigil %s %lx %i %i\n", sigil_names[sigil], altar.west, altar.west->stones[0].degree, altar.east->stones[0].degree);
			fflush(stdout);
			switch(sigil) {
				case aries:
					{
						Runestone *runestone = &altar.west->stones[0];
						int deg = degree(runestone);
						Acolyte *acolyte = &acolytes[deg];
						printf("aries: deg=%i acolyte_runestone=%i\n", deg, acolyte->runestone.degree);
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[chalk_circle.citrine_pos];
						citrine_bowl->runestone_count = 1;
						set_runestone(&citrine_bowl->stones[0], acolyte->runestone.degree);
						increment_citrine_ccw(&chalk_circle);
						break;
					}
				case taurus:
					{
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[chalk_circle.citrine_pos];
						citrine_bowl->runestone_count = 1;
						printf("taurus old_value: %i\n", citrine_bowl->stones[0].degree);
						init_runestone(&citrine_bowl->stones[0]);
						increment_citrine_ccw(&chalk_circle);
						break;
					}
				case gemini:
					{
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[(2 + chalk_circle.citrine_pos) % 5];
						next_run_count = degree(&citrine_bowl->stones[0]);
						printf("Next run count is %i\n", next_run_count);
						break;
					}
				case cancer:
					{
						basin_discarded_tuning_forks++;
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[(1 + chalk_circle.citrine_pos) % 5];
						printf("cancer: regression=%i\n", citrine_bowl->stones[0].degree);
						regress_runestone_n(&altar.east->stones[0], citrine_bowl->stones[0].degree);
						break;
					}
				case leo:
					{
						// TODO we assume stack
						int new_stone = scale_near_altar.sides[0].runestone_count++;
						if (new_stone > RUNESTONE_MAX) {
							printf("Runestones exhausted on scale\n");
							return 1;
						}
						set_runestone(&scale_near_altar.sides[0].stones[new_stone], basin_discarded_tuning_forks);
						balance_scale(&scale_near_altar);
						printf("leo: new_stone=%i basin_discarded_tuning_forks=%i, new_stone_degree=%i\n", new_stone, basin_discarded_tuning_forks, scale_near_altar.sides[0].stones[new_stone].degree);
						break;
					}
				case virgo:
					{
						// TODO assuming capacity 1
						bag_on_second_smallest_tree.runestone_count = 1;
						set_runestone(&bag_on_second_smallest_tree.stones[0], basin_discarded_tuning_forks);
						basin_discarded_tuning_forks = 0;
						break;
					}
				case heavens: // ABSENT!!!
					{
						int from_side;
						if (scale_near_altar.sides[0].runestone_count == scale_near_altar.sides[1].runestone_count) {
							printf("Runestone count violation during heavens.\n"); return 1;
						} else if (scale_near_altar.sides[0].runestone_count > scale_near_altar.sides[1].runestone_count) {
							from_side = 0;
						} else {
							from_side = 1;
						}
						int to_side = 1 - from_side;
						int old_idx = --scale_near_altar.sides[from_side].runestone_count;
						int new_idx = scale_near_altar.sides[to_side].runestone_count++;
						move_runestone(&scale_near_altar.sides[from_side].stones[old_idx], &scale_near_altar.sides[to_side].stones[new_idx]);
						balance_scale(&scale_near_altar);
						break;
					}
				case libra:
					{
						if (scale_near_altar.sides[0].runestone_count == scale_near_altar.sides[1].runestone_count) {
							printf("Runestone count violation during libra.\n"); return 1;
						}
						int from_side = 0;
						if (scale_near_altar.sides[0].runestone_count == 0) {
							from_side = 1;
						} else if (scale_near_altar.sides[1].runestone_count == 0) {
							from_side = 0;
						} else if (scale_near_altar.sides[0].runestone_count > scale_near_altar.sides[1].runestone_count) {
							from_side = 1;
						} else {
							from_side = 0;
						}
						int old_idx = --scale_near_altar.sides[from_side].runestone_count;
						printf("libra from_side=%i old_idx=%i old_value=%i\n", from_side, old_idx, scale_near_altar.sides[from_side].stones[old_idx]);
						altar.west->runestone_count = 1;
						move_runestone(&scale_near_altar.sides[from_side].stones[old_idx], &altar.west->stones[0]);
						balance_scale(&scale_near_altar);
						break;
					}
				case scorpio:
					{
						if (scale_near_altar.sides[0].runestone_count == 0 || 0 == scale_near_altar.sides[1].runestone_count) {
							printf("Runestone count violation during scorpio.\n"); return 1;
						}
						int deg1 = scale_near_altar.sides[0].stones[scale_near_altar.sides[0].runestone_count - 1].degree;
						int deg2 = scale_near_altar.sides[1].stones[scale_near_altar.sides[1].runestone_count - 1].degree;
						altar.east->runestone_count = 1;
						set_runestone(&altar.east->stones[0], deg1 * deg2);
						break;
					}
				case sagittarius:
					{
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[chalk_circle.citrine_pos];
						citrine_bowl->runestone_count = 1;
						set_runestone(&citrine_bowl->stones[0], altar.west->stones[0].degree);
						increment_citrine_ccw(&chalk_circle);
						break;
					}
				case capricorn:
					{
						int bag_degree = bag_on_second_smallest_tree.stones[0].degree;
						int new_degree = invert(bag_degree);
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[chalk_circle.citrine_pos];
						citrine_bowl->runestone_count = 1;
						set_runestone(&citrine_bowl->stones[0], new_degree);
						increment_citrine_ccw(&chalk_circle);
						break;
					}
				case aquarius:
					{
						// CW 1
						increment_citrine_cw(&chalk_circle);
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[chalk_circle.citrine_pos];
						if (citrine_bowl->runestone_count > 1) {
							printf("Violation during aquarius\n"); return 1;
						}
						citrine_bowl->runestone_count = 1;
						bag_on_second_smallest_tree.runestone_count = 1;
						move_runestone(&citrine_bowl->stones[0], &bag_on_second_smallest_tree.stones[0]);
						break;
					}
				case pisces:
					{
						// CW one
						increment_citrine_cw(&chalk_circle);
						Bowl *citrine_bowl = &chalk_circle.bowl_at_point[chalk_circle.citrine_pos];
						if (citrine_bowl->runestone_count > 1) {
							printf("Violation during pisces\n"); return 1;
						}
						citrine_bowl->runestone_count = 1;
						int new_stone = scale_near_altar.sides[0].runestone_count++;
						if (new_stone > RUNESTONE_MAX) {
							printf("Runestones exhausted on scale\n");
							return 1;
						}
						move_runestone(&citrine_bowl->stones[0], &scale_near_altar.sides[0].stones[new_stone]);
						balance_scale(&scale_near_altar);
						break;
					}
				case earth:
					{
						int bag_degree = bag_on_second_smallest_tree.stones[0].degree;
						int new_degree = invert(bag_degree);
						printf("earth: bag_degree=%i new_degree=%i old_count=%i\n", bag_degree, new_degree, scale_near_altar.sides[1].runestone_count);
						int new_stone = scale_near_altar.sides[1].runestone_count++;
						if (new_stone > RUNESTONE_MAX) {
							printf("Runestones exhausted on scale\n");
							return 1;
						}
						set_runestone(&scale_near_altar.sides[1].stones[new_stone], new_degree);
						balance_scale(&scale_near_altar);
						break;
					}
				case susan:
					{
						Bowl *old = altar.east;
						altar.east = altar.west;
						altar.west = old;
						break;
					}
				default:
					printf("Bad instruction\n");
					return 1;
			}
		}
		run_count = next_run_count;
		if (++acolyte_idx < acolyte_count) {
			continue;
		} else {
			break;
		}
	}
	Bowl *citrine_bowl = &chalk_circle.bowl_at_point[(chalk_circle.citrine_pos + 1) % 5];
	printf("Done. %i\n", degree(&citrine_bowl->stones[0]));
	fflush(stdout);
}
