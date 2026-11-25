#include <stdio.h>
#include "tarea.h"

void agregar_tarea(char tareas[][100], int *n){
    printf("Que tarea desea anadir?\n");
    getchar();
    fgets(tareas[*n], 100, stdin);
    (*n)++;
    printf("Tarea anadida. \n");
}

void mostrar_tareas(char tareas[][100], int *n){

    printf("Tareas:\n");
    for(int i = 0;i < *n ; i++){
        printf("%d\t%s\n", (i+1), tareas[i]);
    }
}