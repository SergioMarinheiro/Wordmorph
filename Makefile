CC=gcc
CFLAGS=-O3 -Wall -ansi 

wordmorph: main.o start.o tables.o utils.o LinkedList.o graph.o dijkstra.o
	$(CC) $(CFLAGS) -o wordmorph main.o start.o tables.o utils.o LinkedList.o graph.o dijkstra.o

main.o: main.c start.h utils.h
	$(CC) -c $(CFLAGS) main.c

start.o: start.c start.h utils.h tables.h graph.h dijkstra.h
	$(CC) -c $(CFLAGS) start.c

tables.o: tables.c defs.h tables.h utils.h
	$(CC) -c $(CFLAGS) tables.c

utils.o: utils.c utils.h tables.h graph.h defs.h dijkstra.h
	$(CC) -c $(CFLAGS) utils.c

LinkedList.o: LinkedList.c LinkedList.h defs.h 
	$(CC) -c $(CFLAGS) LinkedList.c

graph.o: graph.c graph.h defs.h utils.h 
	$(CC) -c $(CFLAGS) graph.c

dijkstra.o: dijkstra.c dijkstra.h graph.h defs.h LinkedList.h utils.h
	$(CC) -c $(CFLAGS) dijkstra.c

clean::
	rm -f *.o core a.out wordmorph *~



