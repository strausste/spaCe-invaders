#include "controllo_menu.h"

Difficolta controlloMenu(int pipein) {
    ElementoMenu valoreLetto, astronave, missile;
    Difficolta difficolta;
    difficolta.impostata=false; //se alla funzione gioca questo parametro risulta ancora false, vuol dire che la difficoltà non è stata modificata

    while(true) { //controllo: while collisione (fare flag)              
        read(pipein,&valoreLetto,sizeof(ElementoMenu)); //legge dalla pipe standard (elementi)

        if(valoreLetto.aspetto=='g'){ //lettura astronave
            mvaddch(astronave.y,astronave.x,' ');
            mvaddch(astronave.y,astronave.x+1,' ');
            mvaddch(astronave.y,astronave.x+2,' ');
            astronave=valoreLetto;
            attron(COLOR_PAIR(GIALLO_NERO));
            mvaddstr(valoreLetto.y,valoreLetto.x,"^Y^");
            attroff(COLOR_PAIR(GIALLO_NERO));
        }

        if(valoreLetto.aspetto=='m'){ //lettura missile
            mvaddch(missile.y,missile.x,' ');
            missile=valoreLetto;
            attron(COLOR_PAIR(MAGENTA_NERO));
            mvaddch(valoreLetto.y,valoreLetto.x,'|');
            attroff(COLOR_PAIR(MAGENTA_NERO));
            if(missile.y==RIGA_ELEMENTI) { //controlla se il missile ha raggiunto la riga degli elementi del menù
                cancellaMenu();
                cancellaAstronave();  
                switch(missile.x) { //controlla la colonna colpita alla riga tre
                    case C_CREDITI: 
                    case C_CREDITI+1:
                    case C_CREDITI+2: 
                    case C_CREDITI+3:
                    case C_CREDITI+4: 
                    case C_CREDITI+5:
                    case C_CREDITI+6: 
                        difficolta.inizioGioco=false;
                        kill(missile.pid,1);
                        kill(astronave.pid,1);
                        stampaCrediti();
                        return difficolta;
                    case C_ISTRUZIONI:
                    case C_ISTRUZIONI+1:
                    case C_ISTRUZIONI+2:
                    case C_ISTRUZIONI+3:
                    case C_ISTRUZIONI+4:
                    case C_ISTRUZIONI+5:
                    case C_ISTRUZIONI+6:
                    case C_ISTRUZIONI+7:
                    case C_ISTRUZIONI+8:
                    case C_ISTRUZIONI+9:
                        difficolta.inizioGioco=false;
                        kill(missile.pid,1);
                        kill(astronave.pid,1);
                        istruzioni();
                        return difficolta;
                    case C_OPZIONI:
                    case C_OPZIONI+1:
                    case C_OPZIONI+2:
                    case C_OPZIONI+3:
                    case C_OPZIONI+4:
                    case C_OPZIONI+5:
                    case C_OPZIONI+6:
                        difficolta.inizioGioco=false;
                        kill(missile.pid,1);
                        kill(astronave.pid,1);
                        difficolta=opzioni();
                        return difficolta;
                    case C_GIOCA:
                    case C_GIOCA+1:
                    case C_GIOCA+2:
                    case C_GIOCA+3:
                    case C_GIOCA+4:
                        difficolta.inizioGioco=true;
                        kill(missile.pid,1);
                        kill(astronave.pid,1); 
                        return difficolta;
                    case C_PUNTEGGI:
                    case C_PUNTEGGI+1:
                    case C_PUNTEGGI+2:
                    case C_PUNTEGGI+3:
                    case C_PUNTEGGI+4:
                    case C_PUNTEGGI+5:
                    case C_PUNTEGGI+6:
                    case C_PUNTEGGI+7:
                        difficolta.inizioGioco=false;
                        kill(missile.pid,1);
                        kill(astronave.pid,1);
                        punteggi();
                        return difficolta;
                    case C_ESCI:
                    case C_ESCI+1:
                    case C_ESCI+2:
                    case C_ESCI+3: 
                        kill(missile.pid,1);
                        kill(astronave.pid,1);
                        endwin();
                        kill(0,SIGKILL); //killa tutto gruppo processo
                    case C_GERRY:
                    case C_GERRY+1:
                    case C_GERRY+2:
                    case C_GERRY+3:
                    case C_GERRY+4: 
                        difficolta.inizioGioco=false;
                        kill(missile.pid,1);
                        kill(astronave.pid,1);
                        gerryScotti();
                        return difficolta;
                    default: //se supera la riga degli elementi il processo del missile viene killato
                        mvaddch(missile.y,missile.x,' ');
                        kill(missile.pid,1);
                }
            }
        }
        curs_set(0); //nasconde cursore mouse
        refresh(); //aggiorna  		
    }
}