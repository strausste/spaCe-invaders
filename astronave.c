#include "astronave.h"

void astronave(int pipeout,int pipeinAstronave,Difficolta difficolta) {
    Elemento astronave;
    Elemento valoreLetto;
    Elemento missile[2];

    time_t sparo_attuale,ultimo_sparo;
    
    //inizializzazione astronave:
    astronave.aspetto='g'; //g sta per 'giocatore' (a invece la usiamo per 'alieno')
    astronave.pid=getpid();
    astronave.x=MAXX/2;
    astronave.y=MAXY-1;

    //inizializzazione missile:
    missile[0].aspetto='d'; //missile diagonale destro
  	missile[1].aspetto='s'; //missile diagonale sinistro

    //inizializzazione del tempo attuale: 
    time(&ultimo_sparo);
    ultimo_sparo-=2; //offset di due secondi per consentire primo sparo

    write(pipeout,&astronave,sizeof(Elemento)); //prima scrittura al controllo

    while(true) {
        read(pipeinAstronave,&valoreLetto,sizeof(Elemento)); //legge dalla pipe del controllo la sua nuova posizione (se non c'è stata una collisione con i muri rimane invariata)
        astronave.x=valoreLetto.x;
        astronave.y=valoreLetto.y;

        switch(getch()) { //input utente
            case DX: //Movimento a destra
                astronave.direzione_attuale=DESTRA;
                astronave.x+=1; 
                break;
            case SX: //Movimento a sinistra
                astronave.direzione_attuale=SINISTRA;
                astronave.x-=1; 
                break;
            case SPAZIO: 
                //coordinata x:
                missile[0].x=astronave.x+2; 
                missile[1].x=astronave.x;
                //coordinata y:
                missile[0].y=missile[1].y= astronave.y; //all'inizio coincide con quella dell'astronave
                time(&sparo_attuale); //cattura del tempo attuale
				if(((int)(difftime(sparo_attuale,ultimo_sparo)))>1) { //fonte: https://www.tutorialspoint.com/c_standard_library/c_function_difftime.htm
                    switch(missile[0].pid=fork()){
                        case -1:
                            printf("Errore creazione processo missile destro astronave'"); 
                            _exit(1);
                            break;
                        case 0:  //missile[0] (processo figlio): missile destro
                            missile[0].pid=getpid();
                            while(true) {
                                missile[0].x++;
                                missile[0].y--; 
                                write(pipeout,&missile[0],sizeof(Elemento));
                                usleep(difficolta.delayMissile);
                            }
                        default: //processo padre 
                            switch(missile[1].pid=fork()) {
                                case -1:
                                    printf("Errore creazione processo missile sinistro astronave'"); 
                                    _exit(1);
                                    break;
                                case 0://missile[1] (processo figlio): missile sinistro:  
                                    missile[1].pid=getpid();
                                    while(true) {
                                        missile[1].x--;
                                        missile[1].y--; 
                                        write(pipeout,&missile[1],sizeof(Elemento));
                                        usleep(difficolta.delayMissile);
                                    }
                                default: //astronave
                                    time(&ultimo_sparo); //salva il tempo dell'ultimo sparo
                            }              
                    }
                }    
                break;
        }
        write(pipeout,&astronave,sizeof(Elemento));  //comunica con il controllo
    }
}