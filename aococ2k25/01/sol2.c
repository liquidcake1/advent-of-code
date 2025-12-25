#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const int MARKS_COUNT = 7;
const int MAX_DEGREE = 2187; // 3**7

typedef enum sigil_TAG {
	aries, // ♈       -- pentacle[citrine.post_ccw] = acolyte[west]
	taurus, // ♉      -- pentacle[citrine.post_ccw] = 0
	gemini, // ♊      -- rep(pentacle[citrine.cw.cw])
	cancer, // ♋      -- forks++; east -= pentacle[citrine.cw]
	leo, // ♌         -- scale.left.append(forks)
	virgo, // ♍       -- bag = forks; forks = 0
	heavens, // ^      -- scale.lightest.append(scale.heaviest.pop())  # no equal
	libra, // ♎       -- west = scale.lightest_or_nonempty.pop()
	scorpio, // ♏     -- east = scale.left.top * scale.right.top
	sagittarius, // ♐ -- pentacle[citrine.post_ccw] = west
	capricorn, // ♑   -- pentacle[citrine.post_ccw] = invert(bag)
	aquarius, // ♒    -- bag = pentacle[citrine.pre_cw]; pentacle[citrine] = 0
	pisces, // ♓      -- scale.left.append(pentacle[citrine.pre_cw]); pentacle[citrine] = 0
	earth, // ⏚        -- scale.right.append(invert(bag))
	susan // ©         -- (east, west) = (west, east)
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

char *sigils[] = {
	"♈",
	"♉",
	"♊",
	"♋",
	"♌",
	"♍",
	"^",
	"♎",
	"♏",
	"♐",
	"♑",
	"♒",
	"♓",
	"⏚",
	"©"
};

void out(Sigil s) {
	//printf("Run: %s\n", sigil_names[s]);
	printf("%s", sigils[s]);
}

void pop_left_to_west() {
	// Pre-condition: Scale left is balanced, or left side is one heavier
	out(earth); // add to right
	out(earth); // add to right
	out(libra); // pop left -> west
	out(earth); // pop right * 4
}

void pop_right() {
	// Pre-condition: Right is one heavier
	out(earth);
	out(earth);
	out(earth);
}

void west_to_left() {
	// Zeros pentacle[citrine]
	// Move west onto scale.
	out(sagittarius); // pentacle[orig_citrine] = west
	out(pisces);      // scale.left.append(pentacle[orig_citrine])
}

void number_to_left(int n) {
	// Pre-condition: Scale is balanced
	// Affects: bag, forks, east (can avoid with taurus first)
	// Post-condition: Scale is one heavier, left is number

	out(virgo); // bag = ???, forks = 0
	// forks += digit; east -= digit * pentacle[citrine.cw]
	for(int i=0; i<n; i++) {
		out(cancer);
	}
	out(leo);   // append left
	out(earth); // add to right (to balance)
	//pop_left_to_west();
}


void pop_left_and_add_to_forks() {
	pop_left_to_west();
	out(sagittarius); // west -> cit.post_ccw
	out(taurus);      // cit.post_ccw
			  // pentacle[cit.cw.cw] is old left
	out(gemini);
	out(cancer);
}

int stack[100];
int stack_pos = 0;
int acolytes[26] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};


void recurse_read(FILE *input) {
	int i = fgetc(input);
	if (i == EOF) {
		fprintf(stderr, "Corrupt input; expected symbol, got EOF\n");
		exit(1);
	} else if (i == '(') {
		int oper = fgetc(input);
		int space = fgetc(input);
		if (space != ' ') {
			fprintf(stderr, "Corrupt input; expected space, got %c\n", space);
			exit(1);
		}
		recurse_read(input);
		space = fgetc(input);
		if (space != ' ') {
			fprintf(stderr, "Corrupt input; expected space, got %c\n", space);
			exit(1);
		}
		recurse_read(input);
		int close_paren = fgetc(input);
		if (close_paren != ')') {
			fprintf(stderr, "Corrupt input; expected ), got %c\n", close_paren);
			exit(1);
		}
		fprintf(stderr, "Running %c on %i %i: ", oper, stack[stack_pos-2], stack[stack_pos-1]);
		switch(oper) {
		case EOF:
			fprintf(stderr, "Corrupt input; expected operator, got EOF\n");
			exit(1);
		case '+': {
			int val = stack[--stack_pos];
		      	val = (val + stack[--stack_pos]) % 2187;
			stack[stack_pos++] = val;
			out(virgo); // Reset forks
			for(int i=0; i<2; i++) {
				pop_left_and_add_to_forks();
			}
			// Fork count is now sum.
			out(leo);   // Forks -> scale.left
			out(earth); // Balance
			break;
		}
		case '-': {
			int val = 2187 - stack[--stack_pos];
			fprintf(stderr, " %i ", val);
			val = (val + stack[--stack_pos]) % 2187;
			fprintf(stderr, " %i ", val);
			stack[stack_pos++] = val;
			pop_left_to_west();
			out(sagittarius);  // pentacle[old_cit] = west
			pop_left_to_west();
			out(susan);
			out(cancer);
			out(susan);
			west_to_left();
			out(earth);  // Balance
			break;
		}
		case '*': {
			int val = stack[--stack_pos];
			val = (val * stack[--stack_pos]) % 2187;
			stack[stack_pos++] = val;
			// Multiply top two elements of left.
			pop_left_to_west();
			out(susan);
			pop_left_to_west();
			west_to_left();
			out(heavens);
			out(susan);
			west_to_left();
			out(scorpio);   // multiply top elts -> east
			pop_left_to_west(); // (pop both values, obliterate west)
			out(susan);     // swap east/west
			// West is our value.
			west_to_left();
			out(earth);  // Balance
			break;
		}
		default:
			fprintf(stderr, "Corrupt input; expected operator, got %c\n", oper);
			exit(1);
		}
		fprintf(stderr, " %i\n", stack[stack_pos-1]);
		// Aim: Left has two operands on top.
	// Pre-condition: Left is at most one heavier
	// Post-condition: Left has value appended.
	} else if (i >= 'a' && i <= 'z') {
		// Aries: West altar, write to citrine, CCW
		int acolyte_nr = i - 'a';
		//printf("Acolyte: %i\n", acolyte_nr);

		stack[stack_pos++] = acolytes[acolyte_nr];

		number_to_left(acolyte_nr);
		pop_left_to_west();
		// Pre-condition: west = acolyte_nr
		out(aries);
		// citrine CCW
		// pentacle[citrine.cw] == target_value
		out(pisces); // add to left
		// citrine as-is
		// pentacle[citrine.cw] == 0
		//out(taurus); // WHY???
		out(earth); // add to right (to balance)
	} else if (i >= '0' && i <= '9') {
		int digit = i - '0';
		//printf("Digit: %i\n", digit);
		stack[stack_pos++] = digit;
		number_to_left(digit);
	} else {
		fprintf(stderr, "Corrupt input; expected symbol, got %c\n", i);
		exit(1);
	}
}


int main(int argc, char **argv) {
	FILE *input = fopen(argv[1], "r");
	if (input == NULL) {
		printf("Cannot open input\n"); return 1;
	}
	recurse_read(input);
	pop_left_to_west();
	out(sagittarius);
	fprintf(stderr, "\nAns: %i pos %i\n", stack[0], stack_pos);
}
