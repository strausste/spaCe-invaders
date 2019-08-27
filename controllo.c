//qualche "problema alieni secondo livello-muri" 
#include "controllo.h"

void controllo(int pipeGlobale[2], int daControlloAdAlieni[][2], int daControlloAdAstronave, Difficolta difficolta){ 
    Elemento valoreLetto, astronave, missile[2], alieni[difficolta.numeroAlieni], bomba[difficolta.numeroAlieni]; 
    Elemento bossFinale,bombaBossFinale;

    bool fineGioco=false; 
    bool vittoria=false;
    bool bossFinaleCreato=false;
    
    int alieniRimasti=difficolta.numeroAlieni;
    int viteGiocatore=difficolta.viteAstronave; 
    int punteggio=0;

    char tempchar; //usato per leggere un carattere dallo schermo

    pid_t pid_bossFinale;

    char boss[Y_BOSS][X_BOSS];

    FILE* ptrEsitoPartita=NULL;
    char stampaVittoria[Y_VITTORIA][X_VITTORIA];
    char stampaSconfitta[Y_SCONFITTA][X_SCONFITTA];

    FILE* ptrBoss=NULL;

    FILE* file=NULL;
    Giocatore g; 

    RispostaControllo risposta;
    risposta.flagCollisione=NO_COLLISIONE;
    risposta.secondoLivello=false;
    bool alieniDaModificare[difficolta.numeroAlieni]; //array di booleani che utilizza il controllo per sapere a quali alieni inviare il segnale per trasformarsi in secondo livello (e a quali decrementare le vite)
    bool bossColpito=false;
    bossFinale.vite=10;

    //inizializzazione astronave:
    astronave.x=MAXX/2;
    astronave.y=MAXY-1;

    //inizializzazione missile:
    missile[0].x=MAXX/2+2;
    missile[1].x=MAXX/2;
    missile[0].y=missile[1].y=MAXY-1;
    
    int pipeBoss[2]; //file descriptor per pripe interna del boss creato dal controllo
    
    if(pipe(pipeBoss)==-1) printf("Errore pipe boss");

    for(int i=0;i<difficolta.numeroAlieni;i++) alieniDaModificare[i]=false; 

    //lettura aspetto boss finale:
    ptrBoss=fopen("bossFinale.txt","r"); //apertura file in sola lettura
    if(!ptrBoss && difficolta.bossFinale) {
        mvaddstr(0,0,"Perche' hai eliminato il file 'bossFinale.txt'? Reinseriscilo o deseleziona l'opzione boss finale!");
        refresh();
        sleep(2);
        _exit(1);
    }else if(difficolta.bossFinale){
        //legge da file 
        for(int y=0;y<Y_BOSS;y++) 
            for(int x=0;x<X_BOSS;x++)
                boss[y][x]=fgetc(ptrBoss); //carattere per carattere viene salvato nella matrice
    }
    fclose(ptrBoss); 
    
    do{ 
        //stampa interfaccia prima riga:
        mvprintw(0,1,"Punteggio: %d ",punteggio);
        mvprintw(0,35,"Vite: %d ",viteGiocatore);
        if(!difficolta.bossFinale) mvprintw(0,60,"Alieni rimasti: %d ",alieniRimasti);
        else mvprintw(0,55,"Vite boss: %d ",bossFinale.vite);
        
        
        //close(pipeGlobale[1]); //chiude descrittore in scrittura
		read(pipeGlobale[0],&valoreLetto,sizeof(valoreLetto)); //legge dalla pipe degli elementi
        
        if(valoreLetto.aspetto=='g'){ //lettura astronave
            if(valoreLetto.x<MAXX-3 && valoreLetto.x>0) { //se non c'è alcuna collisione con i muri
                if(valoreLetto.direzione_attuale == DESTRA) tempchar=mvinch(valoreLetto.y,valoreLetto.x+2) & A_CHARTEXT;
                else tempchar=mvinch(valoreLetto.y-1,valoreLetto.x) & A_CHARTEXT;
                if(tempchar=='x'){  //se l'astronave è andata contro una bomba:
                    viteGiocatore--; //il giocatore è stato colpito: perde una vita!
                    punteggio-=20; //giocatore perde punti se è stato colpito da una bomba
                    if(viteGiocatore==0) {
                        fineGioco=true;
                        vittoria=false;
                    }
                }
                //cancella vecchia posizione:
                mvaddch(astronave.y,astronave.x,' ');
                mvaddch(astronave.y,astronave.x+1,' ');
                mvaddch(astronave.y,astronave.x+2,' ');
                //stampa nuova posizione:
                astronave=valoreLetto; //il controllo si salva la nuova posizione dell'astronave
                attron(COLOR_PAIR(GIALLO_NERO));
                mvaddstr(valoreLetto.y,valoreLetto.x,"^Y^");
                attroff(COLOR_PAIR(GIALLO_NERO));
            } else { //se invece c'è stata una collisione con le pareti:
                switch(valoreLetto.direzione_attuale) { //viene assegnata e comunicata la posizione limite in base alla direzione 
                    case DESTRA:
                        astronave.x=MAXX-3;
                        break;
                    case SINISTRA:
                        astronave.x=0;
                        break;  
                    default: 
                        printf("Errore assegnamento nuova posizione astronave (dal controllo)");    
                }
            }
            write(daControlloAdAstronave,&astronave,sizeof(Elemento)); //comunica all'astronave la sua posizione: se non c'è stata alcuna collisione con le pareti, rimane invariata
        }

        if(valoreLetto.aspetto=='d'){ //lettura missile diagonale destro
            attron(COLOR_PAIR(BLU_NERO));
		    if(valoreLetto.y+1 != astronave.y) //evita di cancellare astronave quando si spara la prima volta	
		   		mvaddch(valoreLetto.y+1,valoreLetto.x-1,' '); //cancella la vecchia posizione 
            missile[0]=valoreLetto;
			if(valoreLetto.x<MAXX && valoreLetto.y>0 && valoreLetto.y!=MAXY-1) //scrive solo se non si è fuori schermo o nella riga dell'astronave
				mvaddch(valoreLetto.y,valoreLetto.x,'*');
            else kill(missile[0].pid,1); //se va fuori schermo, viene killato    
            attroff(COLOR_PAIR(BLU_NERO));
	 	}
      
    	if(valoreLetto.aspetto=='s'){ //lettura missile diagonale sinistro
            attron(COLOR_PAIR(MAGENTA_NERO));
			if(valoreLetto.y+1 != astronave.y) //evita di cancellare astronave quando si spara la prima volta
				mvaddch(valoreLetto.y+1,valoreLetto.x+1,' '); //cancella la vecchia posizione
            missile[1]=valoreLetto;
			if(valoreLetto.x>0 && valoreLetto.y>0 && valoreLetto.y!=MAXY-1) //scrive solo se non si è fuori schermo o nella riga dell'astronave
       	    	mvaddch(valoreLetto.y,valoreLetto.x,'*');
            else kill(missile[1].pid,1); //se va fuori schermo, viene killato
            attroff(COLOR_PAIR(MAGENTA_NERO));
    	}

        if(valoreLetto.aspetto=='a' || valoreLetto.aspetto=='o') { //alieno di primo o secondo livello 
            if(valoreLetto.secondoLivello) risposta.vite=alieni[valoreLetto.id].vite=valoreLetto.vite; 
             
            //collisioni orizzontali:
            tempchar=mvinch(valoreLetto.y,valoreLetto.x) & A_CHARTEXT;
            if((tempchar =='/' || tempchar=='\\' || tempchar=='o' || valoreLetto.x<0 || valoreLetto.x>=MAXX) && valoreLetto.x!=alieni[valoreLetto.id].x)
                risposta.flagCollisione=true;
                                                    
            if(risposta.flagCollisione==false){ 
                mvaddch(alieni[valoreLetto.id].y,alieni[valoreLetto.id].x,' '); //cancella la vecchia posizione... 
                mvaddch(alieni[valoreLetto.id].y,alieni[valoreLetto.id].x+1,' ');
                mvaddch(alieni[valoreLetto.id].y+1,alieni[valoreLetto.id].x,' ');
                mvaddch(alieni[valoreLetto.id].y+1,alieni[valoreLetto.id].x+1,' ');
                alieni[valoreLetto.id]=valoreLetto; //...aggiorna posizione
                //stampa:
                if(valoreLetto.aspetto=='a') { //primo livello
                    attron(COLOR_PAIR(VERDE_NERO));
                    mvaddch(valoreLetto.y,valoreLetto.x,'/');
                    mvaddch(valoreLetto.y,valoreLetto.x+1,'\\'); 
                    mvaddch(valoreLetto.y+1,valoreLetto.x,'\\');
                    mvaddch(valoreLetto.y+1,valoreLetto.x+1,'/');
                    attroff(COLOR_PAIR(VERDE_NERO));
                    if(alieniDaModificare[valoreLetto.id]){
                        risposta.secondoLivello=true;
                        alieniDaModificare[valoreLetto.id]=false; 
                    }
                    else risposta.secondoLivello=false;
                }
                else { //secondo livello
                    attron(COLOR_PAIR(CIANO_NERO));
                    mvaddch(valoreLetto.y,valoreLetto.x,valoreLetto.aspetto);
                    mvaddch(valoreLetto.y,valoreLetto.x+1,valoreLetto.aspetto); 
                    mvaddch(valoreLetto.y+1,valoreLetto.x,valoreLetto.aspetto);
                    mvaddch(valoreLetto.y+1,valoreLetto.x+1,valoreLetto.aspetto);
                    attroff(COLOR_PAIR(CIANO_NERO));
                    if(alieniDaModificare[valoreLetto.id]) {
                        risposta.vite--;
                        punteggio+=7-difficolta.tempoBombe;
                        alieniDaModificare[valoreLetto.id]=false;
                    }
                }
            }
            close(daControlloAdAlieni[valoreLetto.id][0]);
            write(daControlloAdAlieni[valoreLetto.id][1],&risposta,sizeof(RispostaControllo)); //controllo comunica ad alieno eventuale collisione
        }

        if(valoreLetto.aspetto=='b') { //bomba alieni
            attron(COLOR_PAIR(ROSSO_NERO));
            tempchar=mvinch(valoreLetto.y-1,valoreLetto.x) & A_CHARTEXT; //fonte: https://docs.oracle.com/cd/E86824_01/html/E54767/mvinch-3curses.html
            
            if(tempchar != '/' && tempchar != '\\' && tempchar != 'o')
                mvaddch(valoreLetto.y-1,valoreLetto.x,' '); //cancella la vecchia posizione della bomba solo se non ha incrociato un alieno
            
            bomba[valoreLetto.id]=valoreLetto;
            tempchar=mvinch(valoreLetto.y,valoreLetto.x) & A_CHARTEXT;
            
            if(tempchar != '/' && tempchar != '\\' && tempchar != 'o')
                mvaddch(valoreLetto.y,valoreLetto.x,'x'); //stampa la bomba soltanto se nella sua posizione non c'è un alieno

            if(bomba[valoreLetto.id].y>=MAXY) kill(bomba[valoreLetto.id].pid,1); //se va fuori schermo, viene killata
  
            //collisioni bomba-astronave
            if(bomba[valoreLetto.id].y==astronave.y && (bomba[valoreLetto.id].x==astronave.x || bomba[valoreLetto.id].x==astronave.x+1 || bomba[valoreLetto.id].x==astronave.x+2)) {
                viteGiocatore--; //il giocatore è stato colpito: perde una vita!
                punteggio-=20; //giocatore perde punti se è stato colpito da una bomba
                if(viteGiocatore==0) {
                    fineGioco=true;
                    vittoria=false;
                }
            }
            attroff(COLOR_PAIR(ROSSO_NERO));
        }

        if(valoreLetto.aspetto=='h') { //bomba boss finale
            attron(COLOR_PAIR(ROSSO_NERO));
            mvaddch(valoreLetto.y-1,valoreLetto.x,' ');
            mvaddch(valoreLetto.y,valoreLetto.x,'x');

            tempchar=mvinch(valoreLetto.y+1,valoreLetto.x) & A_CHARTEXT;
            
            //collisioni bomba-astronave
            if(tempchar == '^' || tempchar == 'Y') {
                viteGiocatore--; //il giocatore è stato colpito: perde una vita!
                punteggio-=20; //giocatore perde punti se è stato colpito da una bomba
                if(viteGiocatore==0) {
                    fineGioco=true;
                    vittoria=false;
                }
            }

            bombaBossFinale=valoreLetto;
            if(bombaBossFinale.y>=MAXY) kill(bombaBossFinale.pid,1); //se va fuori schermo, viene killata

            attroff(COLOR_PAIR(ROSSO_NERO));
        }

        //collisioni alieni-missili:
        for(int i=0;i<2;i++) { //scorre missili
            if(!bossFinaleCreato){ //se non è stato creato il boss finale, scorre gli alieni
                for(int j=0;j<difficolta.numeroAlieni;j++) { //scorre alieni
                    if((missile[i].x==alieni[j].x && missile[i].y==alieni[j].y+1) || (missile[i].x==alieni[j].x+1 && missile[i].y==alieni[j].y+1)
                    || (missile[i].x==alieni[j].x && missile[i].y==alieni[j].y) || (missile[i].x==alieni[j].x+1 && missile[i].y==alieni[j].y)) { 
                        kill(missile[i].pid,1); //missile viene killato
                        missile[i].x=missile[i].y=-1; //assegno valore spazzatura al missile ormai morto così evita di colpire alieni che passano per sbaglio nella sua vecchia posizione

                        //cancella la vecchia posizione dell'alieno morto:
                        mvaddch(alieni[j].y,alieni[j].x,' '); 
                        mvaddch(alieni[j].y,alieni[j].x+1,' ');
                        mvaddch(alieni[j].y+1,alieni[j].x,' ');
                        mvaddch(alieni[j].y+1,alieni[j].x+1,' ');
                        
                        if(!alieni[j].secondoLivello) {//se alieno è di primo livello:
                            punteggio+=5/difficolta.tempoBombe; //punteggio uccisione alieno dipende anche dalla difficoltà
                            alieniDaModificare[j]=true;
                        }else { //se alieno è di secondo livello:
                            if(alieni[j].vite>0) alieniDaModificare[j]=true; //decrementato il numero di vite
                            else { //se alieno ha zero vite (deve morire):
                                alieni[j].x=alieni[j].y=-1; //assegnato valore spazzatura alle coordinate dell'alieno
                                if(alieni[j].vivo) {
                                    kill(alieni[j].pid,1); //uccide alieno di secondo livello
                                    alieni[j].vivo=false;
                                    alieniRimasti--; //decrementa il numero di alieni soltanto la prima volta che lo uccide, non ogni volta che scorre col for e lo trova morto
                                    punteggio+=10/difficolta.tempoBombe;
                                    if(alieniRimasti==0) fineGioco=vittoria=true;
                                } 
                            } 
                        }
                    } 
                }
            }else { //collisioni del boss finale
                if(i==0) //missile destro
                    tempchar=mvinch(missile[i].y-1,missile[i].x+1) & A_CHARTEXT;
                else //missile sinistro
                    tempchar=mvinch(missile[i].y-1,missile[i].x-1) & A_CHARTEXT;
                if(tempchar=='w' || tempchar=='-') {
                    punteggio+=50;
                    mvaddch(missile[i].y,missile[i].x,' ');
                    kill(missile[i].pid,1);
                    missile[i].x=missile[i].y=-1; //assegno valore spazzatura al missile ormai morto 
                    if(bossFinale.vite>0) bossColpito=true;
                    else {
                        kill(bossFinale.pid,1);
                        vittoria=fineGioco=true;
                    }
                }
            } 
        }

        //collisione alieno terreno (o astronave): da mettere nel coso degli alieni
        for(int i=0;i<difficolta.numeroAlieni;i++) {
            if(alieni[i].y==MAXY-2 /*|| (alieni[i].y==astronave.y && alieni[i].x==astronave.x) || ...*/){ //fine partita
                fineGioco=true;
                vittoria=false;          
            }
        }

        if(valoreLetto.aspetto=='j'){ //legge boss finale
            risposta.vite=valoreLetto.vite;
            if(valoreLetto.x<0 || valoreLetto.x>=MAXX-X_BOSS+2) risposta.flagCollisione=true;

            if(!risposta.flagCollisione) { 
                //aggiorna la posizione:
                bossFinale=valoreLetto;

                //stampa
                attron(COLOR_PAIR(GIALLO_NERO)); 
                for(int y=0;y<Y_BOSS;y++) {
                    for(int x=0;x<X_BOSS;x++) {
                        mvaddch(y+bossFinale.y-3,x+bossFinale.x,boss[y][x]);
                        refresh();
                    }
                }
                attroff(COLOR_PAIR(GIALLO_NERO));
                if(bossColpito) {
                        risposta.vite--;
                        if(risposta.vite==0) fineGioco=vittoria=true;
                        bossColpito=false;
                }
            }
            close(pipeBoss[0]);
            write(pipeBoss[1],&risposta,sizeof(RispostaControllo));
        }

        //reinizializzazione
        risposta.secondoLivello=false;
        risposta.flagCollisione=false;

        curs_set(0); //nasconde cursore mouse
        refresh(); //aggiorna  	
        
        //boss finale:
        if(difficolta.bossFinale){
            if(difficolta.bossFinale) {
                if(!bossFinaleCreato){
                    bossFinaleCreato=true;
                    switch(pid_bossFinale=fork()) {
                        case -1:
                            printf("Errore creazione processo boss finale"); 
                            _exit(1);
                            break;
                        case 0:
                            close(pipeGlobale[0]);
                            close(pipeBoss[1]);
                            creaBoss(pipeGlobale[1],pipeBoss[0],difficolta);
                        default: ;
                    }
                }
            } else fineGioco=vittoria=true;
        } 

    }while(!fineGioco);   

    kill(astronave.pid,1);

    //pulisce schermo:
    for(int y=0;y<MAXY;y++){
        for(int x=0;x<MAXX;x++) {
            mvaddch(y,x,' ');
            refresh();
        }
    }

    if(vittoria) {
        ptrEsitoPartita=fopen("youWin.txt","r");
        if(!ptrEsitoPartita){
            mvaddstr(0,0,"Hai vinto, ma hai anche cancellato il file 'youWin.txt', reinseriscilo!");
            sleep(2);
        } else{
            //legge da file: 
            for(int y=0;y<Y_VITTORIA;y++) 
                for(int x=0;x<X_VITTORIA;x++)
                    stampaVittoria[y][x]=fgetc(ptrEsitoPartita); //carattere per carattere viene salvato nella matrice
            
            fclose(ptrEsitoPartita); 

            //stampa:
            attron(COLOR_PAIR(VERDE_NERO)); 
            for(int y=0;y<Y_VITTORIA;y++) 
                for(int x=0;x<X_VITTORIA;x++) 
                    mvaddch(y+7,x+14,stampaVittoria[y][x]);

            refresh();
            sleep(2);
            attroff(COLOR_PAIR(VERDE_NERO));
        } 
    } else { //sconfitta:
        ptrEsitoPartita=fopen("youLose.txt","r");
        if(!ptrEsitoPartita){
            mvaddstr(0,0,"Hai perso e hai anche cancellato il file 'youLose.txt', reinseriscilo!");
            sleep(2);
        }else{
            //legge da file: 
            for(int y=0;y<Y_SCONFITTA;y++) 
                for(int x=0;x<X_SCONFITTA;x++)
                    stampaSconfitta[y][x]=fgetc(ptrEsitoPartita); //carattere per carattere viene salvato nella matrice
            
            fclose(ptrEsitoPartita); 

            //stampa:
            attron(COLOR_PAIR(ROSSO_NERO)); 
            for(int y=0;y<Y_SCONFITTA;y++) 
                for(int x=0;x<X_SCONFITTA;x++) 
                    mvaddch(y+7,x+14,stampaSconfitta[y][x]);

            refresh();
            sleep(2);
            attroff(COLOR_PAIR(ROSSO_NERO));
        } 
    }
    
    mvaddstr(0,0,"Inserisci il tuo nome:");
    refresh();

    scanf("%s",g.nome);
    mvaddstr(1,0,"Hai inserito:");
    mvprintw(2,0,"%s",g.nome); 
    refresh();

    sleep(2);

    file=fopen("highscores.txt","a");
    fprintf(file, "%s %d\n",g.nome,punteggio); //scrive in coda sul file dei punteggi
    fclose(file);

    exit(0);
}
