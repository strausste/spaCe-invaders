CC=gcc #nome del compilatore
CFLAGS=-lncurses #parametri di compilazione: libreria ncurses

progetto:  main.o grafica.o iu.o alieni.o astronave.o controllo.o astronave_menu.o controllo_menu.o gioco.o #l'eseguibile progetto dipende da tutti i file .o
	$(CC) -o progetto main.c grafica.c iu.c alieni.c astronave.c controllo.c astronave_menu.c controllo_menu.c gioco.c $(CFLAGS)

main.o:  main.c iu.c #il file oggetto main.o dipende dal suo main.c e da iu.c; il parametro -c non linka
	$(CC) -c main.c $(CFLAGS) 

iu.o: grafica.c iu.c iu.h #iu.o dipende da grafica.c e da iu.h
	$(CC) -c iu.c $(CFLAGS)

grafica.o: grafica.c grafica.h 
	$(CC) -c grafica.c $(CFLAGS)

alieni.o: alieni.c alieni.h controllo.h
	$(CC) -c alieni.c $(CFLAGS)
	
astronave.o: astronave.c astronave.h controllo.h
	$(CC) -c astronave.c $(CFLAGS)

controllo.o: controllo.c controllo.h grafica.h 
	$(CC) -c controllo.c $(CFLAGS)

astronave_menu.o: astronave_menu.c astronave_menu.h controllo_menu.h iu.h
	$(CC) -c astronave_menu.c $(CFLAGS)

controllo_menu.o: controllo_menu.c controllo_menu.h grafica.h iu.h gioco.h
	$(CC) -c controllo_menu.c $(CFLAGS)

gioco.o: gioco.c gioco.h iu.h alieni.h astronave.h 
	$(CC) -c gioco.c $(CFLAGS)

clean: #rimuove tutti file oggetto ed eseguibile
	rm progetto *.o 