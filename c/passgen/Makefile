debug:
	@cc -std=c23 -fsanitize=address,undefined -fbounds-safety -Wall -Wextra -Wpedantic -Wformat -Werror -o passgen passgen.c

release:
	@cc -std=c23 -O3 -o passgen passgen.c
