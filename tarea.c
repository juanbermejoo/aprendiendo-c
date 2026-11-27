#include <stdio.h>
#include "tarea.h"

int buscar_tarea(Tarea tareas[], int *n,int id ){
    int resultado;
    for (int i= 0 ; i<*n;i++){
        if (tareas[i].id == id)
            resultado = i;
    }
    return resultado;
}

void agregar_tarea(Tarea tareas[], int *n){
    printf("Que tarea desea anadir?\n");
    getchar();
    fgets(tareas[*n].nombre, 100, stdin);
    tareas[*n].id = *n + 1;
    tareas[*n].completada = false;
    (*n)++;
    printf("Tarea anadida. \n");
}

void mostrar_tareas(Tarea tareas[], int *n){

    printf("Tareas:\n");
    for(int i = 0;i < *n ; i++){
        printf("%d\t%s\n", tareas[i].id, tareas[i].nombre);
        printf("Completada: %s\n",
               tareas[i].completada ? "Si" : "No");
    }
}

void completar_tarea(Tarea tareas[], int *n){
    int id;
    printf("Que tarea desea completar? \n");
    scanf("%d", &id);
    tareas[buscar_tarea(tareas, n, id)].completada = true;
}