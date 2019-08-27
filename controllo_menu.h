#ifndef _CONTROLLO_MENU_H
#define _CONTROLLO_MENU_H
    #include <unistd.h> 
    #include <stdbool.h>
    #include "grafica.h"
    #include "iu.h"
    #include "gioco.h"
    #include "difficolta.h"

    //posizione elementi menù (x):
    #define RIGA_ELEMENTI 3
    #define C_CREDITI 2
    #define C_ISTRUZIONI 14
    #define C_OPZIONI 28
    #define C_GIOCA 39
    #define C_PUNTEGGI 50
    #define C_ESCI 62
    #define C_GERRY 72

    typedef struct elemento_menu{
        //posizione oggetto nel menù delle opzioni
        int x;
        int y;
        char aspetto; 
        pid_t pid;
    }ElementoMenu;

    Difficolta controlloMenu(int pipein);

#endif