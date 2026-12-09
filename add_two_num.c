#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_integer(const char **input, int *value)
{
	char *end;
	long parsed;

	errno = 0;
	parsed = strtol(*input, &end, 10);
	if (*input == end || errno == ERANGE || parsed < INT_MIN ||
	    parsed > INT_MAX) {
		return 0;
	}

	*value = (int)parsed;
	*input = end;
	return 1;
}

static int parse_pair(char *input, int *first, int *second)
{
	const char *cursor = input;
	const char *before_spaces;

	while (*cursor == ' ' || *cursor == '\t') {
		cursor++;
	}
	if (!parse_integer(&cursor, first)) {
		return 0;
	}

	before_spaces = cursor;
	while (*cursor == ' ' || *cursor == '\t') {
		cursor++;
	}
	if (*cursor == ',') {
		cursor++;
		while (*cursor == ' ' || *cursor == '\t') {
			cursor++;
		}
	} else if (cursor == before_spaces) {
		return 0;
	}

	if (!parse_integer(&cursor, second)) {
		return 0;
	}
	while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n') {
		cursor++;
	}

	return *cursor == '\0';
}

static int sum_is_out_of_range(int first, int second)
{
	return (second > 0 && first > INT_MAX - second) ||
	       (second < 0 && first < INT_MIN - second);
}

int main(void)
{
	char input[256];
	int first;
	int second;

	printf("Enter two integers separated by a comma: ");
	fflush(stdout);
	if (fgets(input, sizeof(input), stdin) == NULL) {
		fprintf(stderr, "Error: could not read input.\n");
		return EXIT_FAILURE;
	}

	if (strchr(input, '\n') == NULL && !feof(stdin)) {
		fprintf(stderr, "Error: input is too long.\n");
		return EXIT_FAILURE;
	}

	if (!parse_pair(input, &first, &second)) {
		fprintf(stderr, "Error: enter exactly two valid integers, for example 12, 34.\n");
		return EXIT_FAILURE;
	}
	if (sum_is_out_of_range(first, second)) {
		fprintf(stderr, "Error: the sum is outside the range of an int.\n");
		return EXIT_FAILURE;
	}

	printf("Sum: %d\n", first + second);
	return EXIT_SUCCESS;
}
