#ifndef _ALIENI_H //fonte: https://stackoverflow.com/questions/5430019/redefinition-errors-in-h-files
#define _ALIENI_H
    #include "controllo.h"
    #include "gioco.h"
    #include "difficolta.h"
    
    #define MAXY_ALIENI 6 		//massima riga generazione alieni
    #define MINY_ALIENI 3 	    //minima riga generazione  alieni
    #define NUM_ALIENI 10       //numero predefinito di alieni in gioco 

    void creaAlieno(int pipeout, int daControlloAdAlieno, int id, bool primoLivello, int pipeInterna[][2],Difficolta difficolta);
    void creaBoss(int pipeout, int daControlloABoss,Difficolta difficolta);
#endif

