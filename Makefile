all:
	gcc main.c zoo.c -o zoo -Wall -Wextra

clean:
	rm -f zoo
