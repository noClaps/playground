debug:
	@cc -std=c23 -fsanitize=address,undefined -fbounds-safety -Wall -Wextra -Wpedantic -Wformat -Werror -o random random.c

release:
	@cc -std=c23 -O3 -o random random.c
