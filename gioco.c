#include "gioco.h"

void gioca(Difficolta difficolta) { 
    srand(time(NULL)); 		//inizializzazione seed generazione numeri casuali
    initscr(); 				//inizializza schermo di output
    noecho(); 				//nasconde output caratteri digitati
    curs_set(0); 			//nasconde il cursore
    
    if(!difficolta.impostata) { //inizializzazione difficoltà standard:
        difficolta.numeroAlieni=NUM_ALIENI;
        difficolta.delayMissile=100000;
        difficolta.delayAlieni=500000;
        difficolta.tempoBombe=2;
        difficolta.viteAstronave=3;
        difficolta.bossFinale=false;
    }
    
    //file descriptors:
    int pipeGlobale[2]; //pipe usata da tutti per comunicare con il controllo
    int pipeDaControlloAdAlieni[difficolta.numeroAlieni][2]; //pipe usata degli alieni (da controllo agli alieni)
    int pipeInternaAlieni[difficolta.numeroAlieni][2]; //pipe usata dagli alieni (da alieno di primo ad alieno di secondo livello)
    int pipeAstronave[2]; //pipe usata dall'astronave (da controllo all'astronave)
    
    //processi:
    pid_t pid_astronave, pid_alieni[difficolta.numeroAlieni], pid_controllo; 
     
    //creazione pipe globale (controllo):
    if(pipe(pipeGlobale)==-1) {
        printf("Errore creazione pipe globale del gioco.");
        _exit(1);
    };
    
    //creazione pipe alieni:
    for(int i=0; i<difficolta.numeroAlieni; i++) {
        if(pipe(pipeDaControlloAdAlieni[i])==-1) {
            printf("Errore creazione pipe da controllo ad alieni numero %d", i);
            _exit(1);
        }
        if(pipe(pipeInternaAlieni[i])==-1) {
            printf("Errore creazione pipe interna alieni numero %d", i);
            _exit(1);
        }     
    }

    //creazione pipe astronave:
    if(pipe(pipeAstronave)==-1) {
        printf("Errore creazione pipe astronave"); 
        _exit(1);
    }

    switch(pid_astronave=fork()) { 
        case -1:
            printf("Errore creazione processo astronave"); 
            _exit(1);
            break;
        case 0: //astronave
            close(pipeGlobale[0]);   //chiude descrittore in lettura
            close(pipeAstronave[1]); //chiude descrittore in scrittura
            astronave(pipeGlobale[1],pipeAstronave[0],difficolta);
            break;
        default: //padre
            for(int i=0;i<difficolta.numeroAlieni;i++) {
                switch(pid_alieni[i]=fork()) {   //processi alieni
                    case -1:
                        printf("Errore creazione processo alieno %d",i); 
                        _exit(1);
                        break;
                    case 0: //alieno i-esimo
                        srand(time(NULL)-i*2);   //fonte: https://stackoverflow.com/questions/8623131/why-is-rand-not-so-random-after-fork
                        close(pipeGlobale[0]);   //chiude descrittore in lettura 
                        close(pipeDaControlloAdAlieni[i][1]); //chiude il descrittore in scrittura
                        creaAlieno(pipeGlobale[1],pipeDaControlloAdAlieni[i][0],i,true,pipeInternaAlieni,difficolta); //alieno di primo livello
                        break;
                    default: //padre
                        ;
                }
            }
            switch(pid_controllo=fork()) {
                case -1:
                    printf("Errore creazione processo controllo"); 
                    _exit(1);
                    break;
                case 0: //controllo 
                    //chiusura descrittori in lettura:
                    for(int i=0;i<difficolta.numeroAlieni;i++) close(pipeDaControlloAdAlieni[i][0]);  
                    close(pipeAstronave[0]);
                    controllo(pipeGlobale,pipeDaControlloAdAlieni,pipeAstronave[1],difficolta); //chiamata alla funzione di controllo
                default: waitpid(pid_controllo,NULL,0);
            }
    }
    endwin(); //ripristino usuale comportamento del terminale
}
