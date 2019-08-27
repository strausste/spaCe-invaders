#include "iu.h"		

Difficolta menuIniziale() {
    /* La funzione propone un menù iniziale che permette all'utente di selezionare l'operazione da eseguire 
     * Restituisce al chiamante il valore restituito dal controllo (true) */
    Difficolta difficolta;
    difficolta.impostata=false; //la difficoltà non è stata inizializzata
    Difficolta difficoltaTemp;
    pid_t astronave; 

    int fd[2]; //coppia file descriptor per creare pipe
    
    //difficoltaTemp.inizioGioco=false;

    do {
        //creazione pipe 
        if(pipe(fd)==-1) {
            printf("Errore creazione prima pipe menu iniziale!");
            exit(1);
        }
        
        //stampa menù
        attron(COLOR_PAIR(BLU_NERO));
        mvaddstr(RIGA_ELEMENTI,C_CREDITI,"CREDITI");
        mvaddstr(RIGA_ELEMENTI,C_ISTRUZIONI,"ISTRUZIONI");
        mvaddstr(RIGA_ELEMENTI,C_OPZIONI,"OPZIONI");
        mvaddstr(RIGA_ELEMENTI,C_GIOCA,"GIOCA");
        mvaddstr(RIGA_ELEMENTI,C_PUNTEGGI,"PUNTEGGI");
        mvaddstr(RIGA_ELEMENTI,C_ESCI,"ESCI");
        mvaddstr(RIGA_ELEMENTI,C_GERRY,"GERRY");
        attroff(COLOR_PAIR(BLU_NERO));
        refresh();
        
        switch(astronave=fork()) {
            case -1:
                printf("Errore creazione processo astronave menu'"); 
                _exit(1);
                break;
            case 0: //astronave
                close(fd[0]); //chiude descrittore in lettura
                astronaveMenu(fd[1]); 
                break;
            default: //padre=controllo
                close(fd[1]); //chiude descrittore in scrittura
                if(!difficolta.impostata) difficoltaTemp=difficolta=controlloMenu(fd[0]); //se non hai selezionato mai la scelta opzioni..
                else difficoltaTemp=controlloMenu(fd[0]); //altrimenti con la difficoltaTemp non perdi la scelta iniziale
                
                waitpid(astronave,NULL,0);
        } 
    }while(!difficoltaTemp.inizioGioco);

    return difficolta;
   
}

void cancellaMenu(){ 
    for(int x=0;x<MAXX;x++)
        mvaddch(3,x,' '); //cancella tutta la riga 3 dove si trovano gli elementi del menù
    refresh();
}

void istruzioni() { 
    int y_scritte=PRIMA_RIGA_ISTRUZIONI;

    //prima riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X1_ISTRUZIONI,"Benvenuto nel progetto del corso di Sistemi Operativi 1 (2018/19)");
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(CIANO_NERO));
    //y_scritte++: passo alla riga successiva; aggiungo (o meglio sovrascrivo) la scritta in ciano dalla colonna X1_ISTRUZIONI + la lunghezza della stringa precedente!
    mvaddstr(y_scritte++,X1_ISTRUZIONI+strlen("Benvenuto nel progetto del corso di "),"Sistemi Operativi 1"); 
    attroff(COLOR_PAIR(CIANO_NERO));

    //seconda riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X2_ISTRUZIONI,"realizzato da Stefano Salis e da Fabio Mazitelli!"); //stampo stringa in verde
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(GIALLO_NERO));
    mvaddstr(y_scritte,X2_ISTRUZIONI+strlen("realizzato da "),"Stefano Salis"); //stampo primo nome in giallo nelle sue posizioni occupate
    mvaddstr(y_scritte++,X2_ISTRUZIONI+strlen("realizzato da Stefano Salis e da "),"Fabio Mazitelli"); //stampo secondo nome in giallo nelle sue posizioni occupate e poi con l'operatore ++ passo alla riga (y) successiva
    attroff(COLOR_PAIR(GIALLO_NERO));

    //terza riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X3_ISTRUZIONI,"Il progetto e' una rivisitazione del famoso gioco Space Invaders del 1978.");
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(ROSSO_NERO));
    mvaddstr(y_scritte++,X3_ISTRUZIONI+strlen("Il progetto e' una rivisitazione del famoso gioco "),"Space Invaders"); //stampo 'Space Invaders' in rosso nelle sue posizioni occupate
    attroff(COLOR_PAIR(ROSSO_NERO));

    //quarta riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X4_ISTRUZIONI,"La tua missione e' distruggere tutte le navicelle nemiche senza farti colpire");
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(BIANCO_NERO));
    mvaddstr(y_scritte++,X4_ISTRUZIONI+strlen("La tua missione e' distruggere tutte le "),"navicelle nemiche");
    attroff(COLOR_PAIR(BIANCO_NERO));

    //quinta riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X5_ISTRUZIONI,"dalle loro bombe."); 
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(ROSSO_NERO));
    mvaddstr(y_scritte++,X5_ISTRUZIONI+strlen("dalle loro "),"bombe");
    attroff(COLOR_PAIR(ROSSO_NERO));

    //sesta riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X6_ISTRUZIONI,"Hai tre vite e infiniti missili diagonali.");
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(MAGENTA_NERO));
    mvaddstr(y_scritte++,X6_ISTRUZIONI+strlen("Hai tre vite e "),"infiniti missili diagonali");
    attroff(COLOR_PAIR(MAGENTA_NERO));

    //settima riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X7_ISTRUZIONI,"Muovi la tua astronave con le frecce laterali,");
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(GIALLO_NERO));
    mvaddstr(y_scritte,X7_ISTRUZIONI+strlen("Muovi la tua "),"astronave");
    attroff(COLOR_PAIR(GIALLO_NERO));
    attron(COLOR_PAIR(CIANO_NERO));
    mvaddstr(y_scritte++,X7_ISTRUZIONI+strlen("Muovi la tua astronave con le "),"frecce laterali");
    attroff(COLOR_PAIR(CIANO_NERO));

    //ottava riga:
    attron(COLOR_PAIR(VERDE_NERO));
    mvaddstr(y_scritte,X8_ISTRUZIONI,"spara con il tasto SPAZIO e libera la terra dagli invasori.");
    attroff(COLOR_PAIR(VERDE_NERO));
    attron(COLOR_PAIR(CIANO_NERO));
    mvaddstr(y_scritte++,X8_ISTRUZIONI+strlen("spara con il tasto "),"SPAZIO");
    attroff(COLOR_PAIR(CIANO_NERO));
    
    refresh();

    //nona riga:
    attron(COLOR_PAIR(VERDE_NERO));
    for(int i=CINQUE_SEC;i>0;i--){
        mvprintw(y_scritte,X9_ISTRUZIONI,"Ora attendi: %d secondi\n",i);
        refresh();
        sleep(1); //attende 1 secondo
    }
    attroff(COLOR_PAIR(VERDE_NERO));

    //cancella scritte:
    for(int y=PRIMA_RIGA_ISTRUZIONI;y<=y_scritte;y++) 
        for(int x=0;x<MAXX;x++)
            mvaddch(y,x,' '); 

    refresh();
}

void punteggi() {
    FILE* file = NULL;
    int numeroPunteggi=0; 
    Giocatore giocatori[4];
    Giocatore prossimo;
    //int j; //indice per insertion sort
    int minore; //per selection sort

    file=fopen("highscores.txt", "r"); //apertura file in modalità lettura
    if (file) { //se apertura file andata a buon fine
        while (!feof(file)) { //eseguito fino alla fine del file
            fscanf(file,"%s %d\n",giocatori[numeroPunteggi].nome,&giocatori[numeroPunteggi].punteggio); //lettura da file
            giocatori[numeroPunteggi].punteggio*=-1; 
            numeroPunteggi++; //conto righe file
        } 
    
        //selection sort
        for(int i=0;i<=numeroPunteggi-2;i++) {
            minore=i;
            for(int j=i+1;j<=numeroPunteggi-1;j++) 
                if(giocatori[j].punteggio<giocatori[minore].punteggio) minore=j;
            swapGiocatore(&giocatori[minore],&giocatori[i]);
        }
 
        fclose(file);
        if(numeroPunteggi>=3) {
           file=fopen("highscores.txt","w"); //sovrascrive file 
        }
    
        if(numeroPunteggi>3) numeroPunteggi=3;

        for(int i=0;i<numeroPunteggi;i++) { //eseguito fino alla fine del file
            giocatori[i].punteggio*=-1;
            fprintf(file,"%s %d\n",giocatori[i].nome,giocatori[i].punteggio); //lettura da file
        } 

        for(int i=0;i<numeroPunteggi;i++) {
            mvprintw(i,0,"Nome: %s Punteggio: %d\n",giocatori[i].nome,giocatori[i].punteggio); 
            usleep(50000);
            refresh();    
        }
        
        fclose(file); //chiusura file

        sleep(3);

        //pulisce schermo:
        for(int y=0;y<MAXY-1;y++) {
            for(int x=0;x<MAXX;x++) {
                mvaddch(y,x,' ');
                refresh();
            }
        }
    } else {
        mvprintw(RIGA_ERRORE_PUNTEGGI,6,"Il file 'highscores.txt' contenente i punteggi migliori non esiste!");
        mvprintw(RIGA_ERRORE_PUNTEGGI+1,25,"Inseriscilo o gioca per ricrearlo!\n\n");
        refresh();
        
        sleep(3);

        //pulisce schermo:
        for(int y=RIGA_ERRORE_PUNTEGGI;y<MAXY-1;y++) {
            for(int x=0;x<MAXX;x++) {
                mvaddch(y,x,' ');
                refresh();
            }
        } 
    }
}

void swapGiocatore(Giocatore* a,Giocatore* b) {
    Giocatore temp=*a;

    *a=*b;
    *b=temp;
}

Difficolta opzioni() {
    //struttura
    Difficolta difficolta;
    char scelta; 

    //evidenziare lettere scelta di colore diverso come avevamo fatto per istruzioni
    attron(COLOR_PAIR(VERDE_NERO));
    mvprintw(0,0,"Seleziona il livello di difficoltà: ");
    mvprintw(1,0,"(F)acile");
    mvprintw(2,0,"(M)edio");
    mvprintw(3,0,"(D)ifficile");
    mvprintw(4,0,"(I)ncubo (non preoccuparti: la I non sta per Incubo ma per Impossibile)");
    mvprintw(5,0,"(B)oss finale che pero' e' iniziale");
    mvprintw(6,0,"(V)oglio che sia io a decidere i parametri");
    refresh();

    scanf("%c",&scelta);

    switch(scelta) {
        //livello facile:
        case 'f':
        case 'F':
            mvprintw(8,0,"Hai scelto Facile (devi proprio aver paura della modalita' Incubo, eh?)");
            refresh();
            sleep(1); 
            difficolta.numeroAlieni=5; 
            difficolta.delayMissile=100000;
            difficolta.delayAlieni=600000;
            difficolta.tempoBombe=5;
            difficolta.viteAstronave=10;
            difficolta.bossFinale=false;
            difficolta.impostata=true;
            break;
        //livello medio:
        case 'm':
        case 'M':
            mvprintw(8,0,"Hai scelto Medio");
            refresh();
            sleep(1);
            difficolta.numeroAlieni=12; 
            difficolta.delayMissile=200000;
            difficolta.delayAlieni=500000;
            difficolta.tempoBombe=4;
            difficolta.viteAstronave=5;
            difficolta.bossFinale=false;
            difficolta.impostata=true;
            break;
        //livello difficile:    
        case 'd':
        case 'D':
            mvprintw(8,0,"Hai scelto Difficile (bravo, ma dimostra la tua abilita' in Incubo");
            refresh();
            sleep(1);
            difficolta.numeroAlieni=30; 
            difficolta.delayMissile=250000;
            difficolta.delayAlieni=400000;
            difficolta.tempoBombe=3;
            difficolta.viteAstronave=3;
            difficolta.bossFinale=false;
            difficolta.impostata=true;
            break;
        //modalità incubo:
        case 'i':
        case 'I':
            mvprintw(8,0,"Lo hai voluto tu...");
            refresh();
            sleep(1);
            difficolta.numeroAlieni=50; 
            difficolta.delayMissile=260000;
            difficolta.delayAlieni=380000;
            difficolta.tempoBombe=2;
            difficolta.viteAstronave=2;
            difficolta.bossFinale=false;
            difficolta.impostata=true;
            break;
        case 'b':
        case 'B':
            mvprintw(8,0,"Finally a worthy opponent!");
            refresh();
            sleep(1);
            difficolta.numeroAlieni=0; 
            difficolta.delayMissile=60000;
            difficolta.delayAlieni=95000;
            difficolta.tempoBombe=1;
            difficolta.viteAstronave=2;
            difficolta.bossFinale=true;
            difficolta.impostata=true;
            break;    
        //impostazioni personalizzate
        case 'v':
        case 'V':
            mvprintw(8,0,"Inserisci il numero di alieni (default: 10):");
            refresh();
            scanf("%d",&difficolta.numeroAlieni);
            getchar();
            mvprintw(8,strlen("Inserisci il numero di alieni (default: 10):")+1,"%d",difficolta.numeroAlieni);
            mvprintw(9,0,"Inserisci il delay del missile(default: 100000):");
            refresh();
            scanf("%d",&difficolta.delayMissile);
            getchar();
            mvprintw(9,strlen("Inserisci il delay del missile (default: 100000):")+1,"%d",difficolta.delayMissile);
            mvprintw(10,0,"Inserisci il delay interno degli alieni (default: 500000):");
            refresh();
            scanf("%d",&difficolta.delayAlieni);
            getchar();
            mvprintw(10,strlen("Inserisci il delay interno degli alieni (default: 500000):")+1,"%d",difficolta.delayAlieni);
            mvprintw(11,0,"Inserisci il tempo tra una serie di bombe nemiche e l'altra (default: 2):");
            refresh();
            scanf("%d",&difficolta.tempoBombe);
            getchar();
            mvprintw(11,strlen("Inserisci il tempo tra una serie di bombe nemiche e l'altra (default: 2):")+1,"%d",difficolta.tempoBombe);
            mvprintw(12,0,"Inserisci il numero di vite dell'astronave (default: 3):");
            refresh();
            scanf("%d",&difficolta.viteAstronave);
            getchar();
            mvprintw(12,strlen("Inserisci il numero di vite dell'astronave (default: 3):")+1,"%d",difficolta.viteAstronave);
            refresh();
            sleep(1);
            difficolta.bossFinale=false;
            difficolta.impostata=true;
            break;             
        default:
            mvprintw(8,0,"Hai inserito un valore non valido! Si prega di riprovare");
            mvprintw(9,0,"Giocherai con una difficolta predefinita");
            refresh();
            sleep(1);
            //difficolta.numeroAlieni=-1; 
            difficolta.impostata=false;
    }
    attroff(COLOR_PAIR(VERDE_NERO));

    //pulisci schermo
    for(int y=0;y<MAXY;y++) 
        for(int x=0;x<MAXX;x++)
            mvaddch(y,x,' ');

    return difficolta; 
}