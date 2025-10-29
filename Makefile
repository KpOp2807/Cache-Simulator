f1 = csim
f2 = ctuner

all: compileSim compileTuner

compileSim:
	gcc -Wall -Werror -fsanitize=address,undefined -g $(f1).c -o $(f1) -lm

compileTuner:
	gcc -Wall -Werror -fsanitize=address,undefined -g $(f2).c -o $(f2) -lm

clear:
	rm -rf $(f1) $(f2)