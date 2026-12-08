all: carte.o menu.o snake.o main.o
	gcc obj/carte.o obj/menu.o obj/snake.o obj/main.o -o bin/snake -lncurses 

carte.o: src/carte.c
	gcc -c src/carte.c -Wall -g -Iheader -o obj/carte.o

menu.o:	src/menu.c
	gcc -c src/menu.c -Wall -g -Iheader -o obj/menu.o

snake.o: src/snake.c
	gcc -c src/snake.c -Wall -g -Iheader -o obj/snake.o

main.o:	src/main.c
	gcc -c src/main.c -Wall -g -Iheader -o obj/main.o

clean:
	rm -f obj/*.o bin/snake
