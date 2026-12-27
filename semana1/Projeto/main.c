#include <stdio.h>
#include <string.h>
#include "util.h"

int main(void) {
    Livro l;

    strcpy(l.titulo, "Dom Casmurro");
    l.nota = 9.5f;
    strcpy(l.resenha, "Final marcante");

    printf("%s - nota %.1f\n", l.titulo, l.nota);
    printf("   Resenha: %s\n", l.resenha);
    return 0;
    
}
