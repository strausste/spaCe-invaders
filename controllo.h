#ifndef _CONTROLLO_H
#define _CONTROLLO_H
    #include "grafica.h"
    #include "alieni.h"
    #include "difficolta.h"
    #include "iu.h"
    #include <time.h> 	//libreria per gestione tempo 
    
    #define Y_BOSS 7
    #define X_BOSS 16

    typedef enum {DESTRA,SINISTRA,GIU} Direzione; //enumerazione definita per consentire spostamento degli alieni

    typedef struct elemento{
        int x;  				        //coordinata x dell'oggetto
        int y;  				        //coordinata y dell'oggetto
        char aspetto; 			        //carattere identificativo dell'oggetto
        pid_t pid; 				        //pid del processo legato all'oggetto
        int id;					        //id dell'elemento (usato per indicizzare alieni)
        int vite;                       //rappresenta il numero rimanenti di vite per astronave e alieni di secondo livello
        bool secondoLivello;            //solo per alieni
        bool vivo;                      //solo per gli alieni: flag che utilizza il controllo per decrementare numero di alieni nel gioco 
        Direzione direzione_attuale;    //direzione attuale degli alieni
        Direzione direzione_precedente; //direzione precedente degli alieni (per gestire le collisioni)
    }Elemento; 					        //stessa struttura condivisa tra astronave, missili, alieni e bombe

    typedef enum {COLLISIONE_NORMALE,COLLISIONE_SINISTRA,NO_COLLISIONE} Collisione; //enumerazione che differenzia diversi tipi di collisione
    
    typedef struct risposta{
        bool flagCollisione;       //flag che segnala all'alieno una collisione
        bool secondoLivello;       //flag che segnala all'alieno di primo livello di fare la fork
        int vite;                  //il controllo comunica all'alieno di secondo livello il numero di vite rimanenti, così è coerente la risposta dell'alieno al controllo
    }RispostaControllo;

   void controllo(int pipeGlobale[2], int daControlloAdAlieni[][2], int daControlloAdAstronave, Difficolta difficolta);
#endif
