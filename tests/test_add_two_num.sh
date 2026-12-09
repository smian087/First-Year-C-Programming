#!/bin/sh
set -eu

expect_sum() {
	input=$1
	expected=$2
	output=$(printf '%s\n' "$input" | ./add_two_num 2>&1)
	case "$output" in
		*"Sum: $expected") ;;
		*)
			printf 'Expected sum %s for input "%s"; got:\n%s\n' \
				"$expected" "$input" "$output" >&2
			exit 1
			;;
	esac
}

expect_failure() {
	input=$1
	if printf '%s\n' "$input" | ./add_two_num >/dev/null 2>&1; then
		printf 'Expected failure for input "%s"\n' "$input" >&2
		exit 1
	fi
}

expect_sum '12, 34' 46
expect_sum '-12 7' -5
expect_sum '2147483647, 0' 2147483647
expect_sum '0, -2147483648' -2147483648
expect_failure '1, two'
expect_failure '1, 2, 3'
expect_failure '2147483647, 1'
expect_failure '-2147483648, -1'
expect_failure '2147483648, 0'

printf 'All tests passed.\n'
