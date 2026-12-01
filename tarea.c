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
    
    char respuesta;
    printf("Desea autoeliminar la tarea una vez completada?\t(y/n)\n");
    scanf("%c", &respuesta);
    if (respuesta == 'y' ||
        respuesta == 'Y'){
            tareas[*n].autoeliminar = true;
            printf("Funcion de autoeliminado activada. \n");
        }
    else{               /*Si introduce un caracter no aceptado se dara por sentado que no queria activarla*/
        tareas[*n].autoeliminar = false;
    }
        
        printf("Tarea anadida. \n");
        (*n)++;
    }

void mostrar_tareas(Tarea tareas[], int *n){

    printf("Tareas:\n");
    for(int i = 0;i < *n ; i++){
        printf("%d\t%s\tCompletada: %s\tAutocompletado %s\n", tareas[i].id, tareas[i].nombre, tareas[i].completada ? "Si" : "No", tareas[i].autoeliminar ? "Si" : "No");
    }
}

void eliminar_tarea(Tarea tareas[],int j,  int *n){
    
    for (int i = j; i < *n ; i++){
        tareas[i] = tareas[i+1];
        tareas[i].id-- ;
    }
    *n = *n -1;
}

void completar_tarea(Tarea tareas[], int *n){
    int id, i;
    printf("Que tarea desea completar? \n");
    scanf("%d", &id);
    i = buscar_tarea(tareas, n, id);
    tareas[i].completada = true;

    if (tareas[i].autoeliminar)
        eliminar_tarea(tareas,i, n);
}

void eliminar_tarea_any(Tarea tareas[], int *n){
    int id,j;
    printf("Que tarea desea eliminar? \n");
    scanf("%d", &id);
    j = buscar_tarea(tareas, n, id);
    eliminar_tarea(tareas,j, n);
}