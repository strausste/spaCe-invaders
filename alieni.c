#include "alieni.h" 

/**
 * La funzione permette di creare alieni di primo e di secondo livello differenziati dal parametro 'primoLivello':
 * true crea alieni di primo livello, false crea alieni di secondo livello. 
 * Gli alieni dopo aver inizializzato la propria posizione (casuale per il primo livello, letta dal padre attraverso la pipeInterna
 * per il secondo livello), scrivono una prima volta la loro posizione all'astronave e da quel momento entrano in un ciclo infinito
 * dove leggono una risposta dal controllo che comunica loro eventuali collisioni con missili o altri alieni e si comportano di conseguenza
 * e dove infine scrivono la loro posizione aggiornata al controllo.
 * Casualmente rilasciano bombe e/o scendono verso il giocatore.
 * Se il controllo comunica all'alieno di primo livello una collisione con un missile del giocatore, l'alieno esegue una fork e si crea 
 * un nuovo alieno di secondo livello.
 * */

void creaAlieno(int pipeout, int daControlloAdAlieno, int id, bool primoLivello, int pipeInterna[][2],Difficolta difficolta) {
    Elemento alieno;
    Elemento bomba;
    RispostaControllo risposta;

    time_t bomba_attuale,ultima_bomba;
    time(&ultima_bomba); //inizializazzione tempo

    if(primoLivello) { //inizializzazione alieno di primo livello:
        //inizializzazione alieno di primo livello:
        alieno.aspetto='a';
        alieno.direzione_precedente=alieno.direzione_attuale=(Direzione)rand()%2; //direzione di partenza random
        alieno.secondoLivello=false;
        //ascissa:
        alieno.x=rand()%(MAXX-1); 
        if(alieno.x%2==1){ //se ascissa dispari:
            if(alieno.x+2==MAXX) alieno.x--; //diventa pari ed evita collisione con il muro
            else alieno.x++; //diventa pari
        }
        //ordinata:
        alieno.y=1+rand()%(MAXY/2-1);	
        if(alieno.y%2==1) alieno.y++; //se è dispari, diventa pari
    }else { //alieno di secondo livello:
        //alieno di secondo livello recupera informazioni dal padre:  
        close(pipeInterna[id][1]);  //chiude descrittore in scrittura
        read(pipeInterna[id][0],&alieno,sizeof(Elemento)); //legge dalla propria pipe contrassegnata dall'id
        alieno.secondoLivello=true;
        alieno.aspetto='o'; //nuovo aspetto
        alieno.vite=1; //alieni di secondo livello hanno due vite
    } 

    //inizializzazione pid, id e risposta:
    alieno.pid=getpid(); 
    alieno.id=id;
    alieno.vivo=true; 
        
    //scrittura della iniziale al controllo:
    write(pipeout,&alieno,sizeof(Elemento));

    while(true){
        usleep(difficolta.delayAlieni); //sincronizzazione alieni
        
        read(daControlloAdAlieno,&risposta,sizeof(RispostaControllo)); //legge risposta del controllo (una pipe per ogni alieno)
        
        if(!primoLivello) alieno.vite=risposta.vite;

        if(primoLivello && risposta.secondoLivello){ //se l'alieno è di primo livello e riceve la risposta del controllo di diventare di secondo livello...
            switch(alieno.pid=fork()){ //...crea un nuovo processo
                case -1:
                    printf("Errore creazione processo secondo livello alieni"); 
                    _exit(1);
                    break;
                case 0:
                    creaAlieno(pipeout,daControlloAdAlieno,id,false,pipeInterna,difficolta); //crea alieno di secondo livello
                    break;
                default:
                    close(pipeInterna[id][0]); //chiude descrittore in lettura
                    write(pipeInterna[id][1],&alieno,sizeof(Elemento)); //trasmette al figlio la sua vecchia posizione
                    waitpid(alieno.pid,NULL,0); //aspetta che termini il figlio
                    kill(getpid(),1); //quando termina il figlio (ucciso dal controllo), termina anche questo processo
            }
        } 

        if(risposta.flagCollisione){
            switch(alieno.direzione_attuale){
                case DESTRA:
                    alieno.direzione_attuale=SINISTRA; //rimbalzo e va verso sinistra
                    alieno.x-=2;
                    break;     
                case SINISTRA:
                    alieno.direzione_attuale=DESTRA; //rimbalzo e va verso destra
                    alieno.x+=2;
                    break;
                case GIU:
                    alieno.direzione_attuale=alieno.direzione_precedente; //se è giù e collide con un alieno sotto di lui, scenderà in un altro momento
                    alieno.y-=2; //annulla il movimento verso l'alto
                    break;
                default:
                    printf("Errore collisioni alieno");    
            }             
        }

        if(alieno.direzione_precedente!=GIU && rand()%10==0) alieno.direzione_attuale=GIU; //0.1 di probabilità di scendere alla riga sotto (se non stava già scendendo)
        
        switch(alieno.direzione_attuale) { //movimento 
            case GIU: 
                alieno.y+=2; //scende
                alieno.direzione_attuale=(Direzione)rand()%2; //nuova direzione random tra sinistra e destra
                alieno.direzione_precedente=GIU;
                break; 
            case DESTRA:
                alieno.x+=2; 
                alieno.direzione_precedente=DESTRA;
                break;
            case SINISTRA:
                alieno.x-=2;
                alieno.direzione_precedente=SINISTRA;
                break;
            default: exit(-1);
        }

        //bombe:
        time(&bomba_attuale); //cattura del tempo attuale
        if(((int)(difftime(bomba_attuale,ultima_bomba)))>difficolta.tempoBombe) { //fonte: https://www.tutorialspoint.com/c_standard_library/c_function_difftime.htm
            //inizializzazione bomba:
            bomba.aspetto='b';
            bomba.x=alieno.x;
            bomba.y=alieno.y;
            bomba.id=alieno.id;

            switch(bomba.pid=fork()){
                case -1:
                    printf("Errore creazione processo bomba alieni"); 
                    _exit(1);
                break;
                case 0: //bomba
                    bomba.pid=getpid();
                    while(true){
                        bomba.y++;
                        write(pipeout,&bomba,sizeof(Elemento));
                        usleep(difficolta.delayAlieni/2); 
                    }
                    break;
                default: //padre-alieno
                    time(&ultima_bomba); //salva il tempo dell'ultima bomba
            }
        }
        
        //scrittura sulla pipe verso il contollo per comunicare movimento:
        write(pipeout,&alieno,sizeof(Elemento));
    }
}


void creaBoss(int pipeout, int daControlloABoss,Difficolta difficolta) {
    Elemento boss;
    Elemento bomba; 
    RispostaControllo risposta;

    time_t bomba_attuale,ultima_bomba;
    time(&ultima_bomba); //inizializazzione tempo

    //inizializzazione boss finale:
    boss.aspetto='j';
    boss.direzione_precedente=boss.direzione_attuale=DESTRA; //direzione di partenza random
    boss.x=0;
    boss.y=5;
    boss.vite=10; 

    //inizializzazione pid, id e risposta:
    boss.pid=getpid(); 
        
    //scrittura della iniziale al controllo:
    write(pipeout,&boss,sizeof(Elemento));

    while(true){
        usleep(difficolta.delayAlieni); //sincronizzazione alieni
        
        read(daControlloABoss,&risposta,sizeof(RispostaControllo)); //legge risposta del controllo (una pipe per ogni alieno)
        boss.vite=risposta.vite;

        if(risposta.flagCollisione){
            switch(boss.direzione_attuale){
                case DESTRA:
                    boss.direzione_attuale=SINISTRA; //rimbalzo e va verso sinistra
                    boss.x-=2;
                    break;     
                case SINISTRA:
                    boss.direzione_attuale=DESTRA; //rimbalzo e va verso destra
                    boss.x+=2;
                    break;
                case GIU:
                    boss.direzione_attuale=boss.direzione_precedente; //se è giù e collide con un alieno sotto di lui, scenderà in un altro momento
                    boss.y-=2; //annulla il movimento verso l'alto
                    break;
                default: //gestire errore/i
                    printf("Errore collisioni boss finale");    
            }             
        }

        //if(alieno.direzione_precedente!=GIU && rand()%10==0) alieno.direzione_attuale=GIU; //0.1 di probabilità di scendere alla riga sotto (se non stava già scendendo)
        
        switch(boss.direzione_attuale) { //movimento 
            case GIU: 
                boss.y+=2; //scende
                boss.direzione_attuale=(Direzione)rand()%2; //nuova direzione random tra sinistra e destra
                boss.direzione_precedente=GIU;
                break; 
            case DESTRA:
                boss.x+=2; 
                boss.direzione_precedente=DESTRA;
                break;
            case SINISTRA:
                boss.x-=2;
                boss.direzione_precedente=SINISTRA;
                break;
            default: exit(-1);
        }
  
        //bombe:
        if(rand()%2==0) { //fonte: https://www.tutorialspoint.com/c_standard_library/c_function_difftime.htm
            //inizializzazione bomba:
            bomba.aspetto='h';
            bomba.x=boss.x+(rand()%(boss.x+13-boss.x+1));
            bomba.y=boss.y+4;

            switch(bomba.pid=fork()){
                case -1:
                    printf("Errore creazione processo bomba boss finale"); 
                    _exit(1);
                break;
                case 0: //bomba
                    bomba.pid=getpid();
                    while(true){
                        bomba.y++;
                        write(pipeout,&bomba,sizeof(Elemento));
                        usleep(difficolta.delayAlieni); 
                    }
                    break;
                default: 
                    ;
            }
        } 
        
        //scrittura sulla pipe verso il contollo per comunicare movimento:
        write(pipeout,&boss,sizeof(Elemento));
    }
}