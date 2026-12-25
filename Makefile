CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99
OBJS = main.o menu.o adherents.o livres.o emprunts.o fichiers.o utils.o
EXEC = bibliotheque

.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c adherents.h utils.h emprunts.h fichiers.h livres.h menu.h
	$(CC) $(CFLAGS) -c main.c

menu.o: menu.c menu.h utils.h
	$(CC) $(CFLAGS) -c menu.c

adherents.o: adherents.c adherents.h utils.h menu.h
	$(CC) $(CFLAGS) -c adherents.c

livres.o: livres.c livres.h utils.h menu.h
	$(CC) $(CFLAGS) -c livres.c

emprunts.o: emprunts.c emprunts.h utils.h menu.h
	$(CC) $(CFLAGS) -c emprunts.c

fichiers.o: fichiers.c fichiers.h utils.h
	$(CC) $(CFLAGS) -c fichiers.c

utils.o: utils.c utils.h
	$(CC) $(CFLAGS) -c utils.c

clean:
	rm -f $(OBJS) $(EXEC) $(EXEC).exe
