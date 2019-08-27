#include "grafica.h"

void inizializzaColori(){
	//inizializza colori: fonte:https://www.linuxjournal.com/content/programming-color-ncurses
	if(has_colors()) {
		start_color();
		init_pair(VERDE_NERO,COLOR_GREEN,COLOR_BLACK);
        init_pair(GIALLO_NERO,COLOR_YELLOW,COLOR_BLACK);
        init_pair(CIANO_NERO,COLOR_CYAN,COLOR_BLACK);
        init_pair(MAGENTA_NERO,COLOR_MAGENTA,COLOR_BLACK);
        init_pair(BLU_NERO,COLOR_BLUE,COLOR_BLACK);
        init_pair(ROSSO_NERO,COLOR_RED,COLOR_BLACK);
        init_pair(BIANCO_NERO,COLOR_WHITE,COLOR_BLACK);
	}
}

void stampaLogo() {
    char logo[MAXY][MAXX+1]; //matrice di caratteri che contiene appunto i caratteri del logo
    
    initscr(); 				//inizializza schermo di output
    noecho(); 				//nasconde output caratteri digitati
    curs_set(0); 			//nasconde il cursore
    
	//riempimento matrice
    strcpy(logo[0],LOGO_0);
    strcpy(logo[1],LOGO_1);
    strcpy(logo[2],LOGO_2);
    strcpy(logo[3],LOGO_3);
    strcpy(logo[4],LOGO_4);
    strcpy(logo[5],LOGO_5);
    strcpy(logo[6],LOGO_6);
    strcpy(logo[7],LOGO_7);
    strcpy(logo[8],LOGO_8);
    strcpy(logo[9],LOGO_9);
    strcpy(logo[10],LOGO_10);
    strcpy(logo[11],LOGO_11);
    strcpy(logo[12],LOGO_12);
    strcpy(logo[13],LOGO_13);
    strcpy(logo[14],LOGO_14);
    strcpy(logo[15],LOGO_15);
    strcpy(logo[16],LOGO_16);
    strcpy(logo[17],LOGO_17);
    strcpy(logo[18],LOGO_18);
    strcpy(logo[19],LOGO_19);
    strcpy(logo[20],LOGO_20);
    strcpy(logo[21],LOGO_21);
    strcpy(logo[22],LOGO_22);
    strcpy(logo[23],LOGO_23);

    inizializzaColori();
	
	do {
		for(int i=0;i<MAXY;i++){
			for(int j=0;j<MAXX;j++) {
				if(logo[i][j]!='M') attron(COLOR_PAIR(VERDE_NERO)); //se trova un carattere diverso dallo sfondo 'M', attiva i colori
				mvaddch(i,j,logo[i][j]);
				if(logo[i][j]!='M') attroff(COLOR_PAIR(VERDE_NERO));
				refresh();
			}
		}
	}while(getch()!=SPAZIO); //prosegue soltanto quando utente preme spazio come suggerisce il menù

	//cancella tutta la stampa
	for(int i=0;i<MAXY;i++){
        for(int j=0;j<MAXX;j++) {
            mvaddch(i,j,' ');
        }
	}

    refresh();
    endwin(); 
}
 
void cancellaAstronave(){ 
    for(int x=0;x<MAXX;x++)
        mvaddch(MAXY-1,x,' '); //cancella la riga dove si trova l'astronave
    
    refresh();
}

void stampaCrediti() {
    //colonna posizionamento scritte su schermo
    int x1=10;
    int x2=MAXX-25; 

    attron(COLOR_PAIR(CIANO_NERO));
    for(int y=MAXY-1;y>=0;y--) {
        mvaddstr(y-1,x1,"Creato da:");
        mvaddstr(y,x1,"STEFANO SALIS");
        mvaddstr(y-1,x2,"Creato da:");
        mvaddstr(y,x2,"FABIO MAZZITELLI");
        refresh();
        usleep(RITARDO_CREDITI);
        for(int x=0;x<MAXX;x++) mvaddch(y,x,' '); //cancella riga 
        refresh();
    }
    attroff(COLOR_PAIR(CIANO_NERO));
    
    refresh();
    endwin(); 
}

void gerryScotti() { //Easter Egg
    FILE* ptrGerry=NULL;
    ptrGerry=fopen("gerry.txt","r"); //apertura file in sola lettura
    char gerry[MAXY][X_GERRY];

    if(!ptrGerry) {
        mvaddstr(0,0,"Perche' hai eliminato il file 'gerry.txt':c ? Reinseriscilo!");
        refresh();
        sleep(2);
        for(int x=0;x<X_GERRY;x++) {
            mvaddch(0,x,' ');
            refresh();
        }
        return;
    }
    
    //legge da file 
    for(int y=0;y<MAXY;y++) 
        for(int x=0;x<X_GERRY;x++)
            gerry[y][x]=fgetc(ptrGerry); //carattere per carattere viene salvato nella matrice

    fclose(ptrGerry); 
    //stampa
    attron(COLOR_PAIR(GIALLO_NERO)); 
    for(int y=0;y<MAXY;y++) {
        for(int x=0;x<X_GERRY;x++) {
            mvaddch(y,x,gerry[y][x]);
            refresh();
        }
    }
    attroff(COLOR_PAIR(GIALLO_NERO));

    sleep(2);

    //pulisce schermo
    for(int y=0;y<MAXY;y++) {
        for(int x=0;x<X_GERRY;x++) {
            mvaddch(y,x,' ');
            refresh();
        }
    }
}