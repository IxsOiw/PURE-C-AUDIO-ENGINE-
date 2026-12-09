
default:
	gcc -Wall -Wextra -fsanitize=address -g main.c wav.c osc.c -o main && ./main
