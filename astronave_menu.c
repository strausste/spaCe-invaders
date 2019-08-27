#include "astronave_menu.h"

void astronaveMenu(int pipeout) {
    ElementoMenu astronave, missile;

    //inizializzazione astronave e missile
    astronave.aspetto='g';
    astronave.pid=getpid();
    missile.aspetto='m';
    
    missile.x=astronave.x=MAXX/2;
    missile.y=astronave.y=MAXY-1;

    while(true) {
        sleep(0.5);
        switch(getch()) { //input utente
            case DX:
                if (astronave.x<MAXX-3) {  //Movimento a destra
                    if(astronave.x==C_CREDITI+2) { 
                        astronave.x=C_ISTRUZIONI+3;                                
                        missile.x=C_ISTRUZIONI+3;
                    } else if(astronave.x==C_ISTRUZIONI+3){
                        astronave.x=C_OPZIONI+2;
                        missile.x=C_OPZIONI+2;
                    } else if(astronave.x==C_OPZIONI+2){
                        astronave.x=C_GIOCA+1;
                        missile.x=C_GIOCA+1;                                    
                    } else if(astronave.x==C_GIOCA+1){
                        astronave.x=C_PUNTEGGI+3;
                        missile.x=C_PUNTEGGI+3;
                    } else if(astronave.x==C_PUNTEGGI+3){
                        astronave.x=C_ESCI+1;
                        missile.x=C_ESCI+1;
                    } else if(astronave.x==C_ESCI+1){
                        astronave.x=C_GERRY+1;
                        missile.x=C_GERRY+1;
                    }
                }
                break;
            case SX:
                if (astronave.x>0) {  //Movimento a sinistra
                    if(astronave.x==C_GERRY+1) {            
                        astronave.x=C_ESCI+1;                                
                        missile.x=C_ESCI+1;
                    } else if(astronave.x==C_ISTRUZIONI+3){
                        astronave.x=C_CREDITI+2;
                        missile.x=C_CREDITI+2;
                    } else if(astronave.x==C_OPZIONI+2){
                        astronave.x=C_ISTRUZIONI+3;
                        missile.x=C_ISTRUZIONI+3;
                    } else if(astronave.x==C_GIOCA+1){
                        astronave.x=C_OPZIONI+2;
                        missile.x=C_OPZIONI+2;
                    } else if(astronave.x==C_PUNTEGGI+3){
                        astronave.x=C_GIOCA+1;
                        missile.x=C_GIOCA+1;
                    } else if(astronave.x==C_ESCI+1){
                        astronave.x=C_PUNTEGGI+3;
                        missile.x=C_PUNTEGGI+3;
                    }
                }
                break;
            case SPAZIO: //spara verso comando scelto
                switch(fork()) { 
                    case -1:
                        printf("Errore creazione processo missile astronave menu'"); 
                        _exit(1);
                        break;
                    case 0:
                        missile.pid=getpid();
                        while(true) {
                            missile.y--;
                            write(pipeout,&missile,sizeof(ElementoMenu));
                            usleep(30000); //ritardo del missile (breve perchè si tratta del menù)
                        }
                    default: ;
                }
        }
        write(pipeout,&astronave,sizeof(ElementoMenu));
    }
}