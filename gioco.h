#ifndef _GIOCO_H
#define _GIOCO_H
    #include <stdio.h> 			//libreria per funzioni standard input/output
    #include <stdbool.h> 		//libreria per la gestione dei booleani (bool diventa alias di _Bool)
    #include "iu.h"	
    #include "alieni.h"
    #include "astronave.h"
    #include "controllo.h"
    #include "difficolta.h"

    #define Y_VITTORIA 6
    #define X_VITTORIA 51
    #define Y_SCONFITTA 6
    #define X_SCONFITTA 53

    void gioca(Difficolta difficolta);
#endif