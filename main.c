#include "iu.h"	
/* 
 * Compilare con il comando make, eseguire con ./progetto
 */

int main() { 
	initscr(); 				//inizializza schermo di output
    noecho(); 				//nasconde output caratteri digitati
    curs_set(0); 			//nasconde il cursore

	Difficolta difficolta;

    stampaLogo();
	difficolta=menuIniziale();
	gioca(difficolta);
	
	return 0;
}