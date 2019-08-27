#ifndef _IU_H
#define _IU_H
    #include "grafica.h"        //libreria "personale" per gestire colori e stampe particolari
    #include "controllo_menu.h"
    #include "astronave_menu.h"
    #include "gioco.h"
    #include "difficolta.h"
    
    #define MAX_STR 24 //dimensione massima stringa

    #define CINQUE_SEC 5
    #define PRIMA_RIGA_ISTRUZIONI 6
    #define X1_ISTRUZIONI 10
    #define X2_ISTRUZIONI 15
    #define X3_ISTRUZIONI 3
    #define X4_ISTRUZIONI 2
    #define X5_ISTRUZIONI 30
    #define X6_ISTRUZIONI 17
    #define X7_ISTRUZIONI 15
    #define X8_ISTRUZIONI 10
    #define X9_ISTRUZIONI 25

    #define RIGA_ERRORE_PUNTEGGI 6

    //input utente:												
    #define SX 68		//freccia sinistra												
    #define DX 67		//freccia destra												
    #define SPAZIO 32	//barra spaziatrice

    typedef struct giocatore{
        char nome[MAX_STR];
        int punteggio;
        bool inizializzato;
    }Giocatore;

    Difficolta menuIniziale();  
    void cancellaMenu();
    void istruzioni();
    void punteggi();
    void swapGiocatore(Giocatore* a,Giocatore* b);
    Difficolta opzioni();
    
#endif