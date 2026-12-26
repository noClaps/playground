debug:
	@cc -std=c23 -fsanitize=address,undefined -fbounds-safety -Wall -Wextra -Wpedantic -Werror -o psc psc.c

release:
	@cc -std=c23 -O3 -o psc psc.c
