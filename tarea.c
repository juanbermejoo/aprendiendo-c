#include <stdio.h>
#include <string.h>
#include "tarea.h"
#include "database.h"

int buscar_tarea(Tarea tareas[], int n,int id ){
    for (int i= 0 ; i< n;i++){
        if (tareas[i].id == id)
            return i;
    }
    return -1;
}

void agregar_tarea(Tarea tareas[], int *n, sqlite3 *db){



    printf("\nQue tarea desea anadir?\n");
    getchar();
    fgets(tareas[*n].nombre, 15, stdin);
    tareas[*n].nombre[strcspn(tareas[*n].nombre, "\n")] = '\0';
    printf("\nDescripcion: \n");
    fgets(tareas[*n].descripcion, 255, stdin);
    tareas[*n].descripcion[strcspn(tareas[*n].descripcion, "\n")] = '\0';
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
        
    printf("Tarea anadida al struct. \n");
    
    int rc = agregar(db, 
        tareas[*n].id, 
        tareas[*n].nombre, 
        tareas[*n].descripcion, 
        tareas[*n].completada, 
        tareas[*n].autoeliminar);
        
    if (rc != SQLITE_DONE)
        printf("Error añadiendo la tarea: %s\n", sqlite3_errmsg(db));
    (*n)++;
    }

void mostrar_tareas(Tarea tareas[], int *n){


    printf("Tareas:\n");
    for(int i = 0;i < *n ; i++){
        printf("\n%d\t%s\t%s\tCompletada: %s\tAutocompletado %s\n\n",
        tareas[i].id, tareas[i].nombre, tareas[i].descripcion, tareas[i].completada ? "Si" : "No",
        tareas[i].autoeliminar ? "Si" : "No");
    }
}

void eliminar_tarea(Tarea tareas[],int j,  int *n, sqlite3 *db){

    int id = tareas[j].id;
    int delete(db, id);

    int sync(db, tareas);

}

void completar_tarea(Tarea tareas[], int *n,sqlite3 *db){
    int id, i;
    printf("Que tarea desea completar? \n");
    scanf("%d", &id);
    i = buscar_tarea(tareas, *n, id);
    if ( i == -1 ){
        printf("Numero de ID incorrecto. \n");
        return;
    }
    tareas[i].completada = true;

    if (tareas[i].autoeliminar)
        eliminar_tarea(tareas,i, n,db);
}

void eliminar_tarea_any(Tarea tareas[], int *n){
    int id,i;
    printf("Que tarea desea eliminar? \n");
    scanf("%d", &id);
    i = buscar_tarea(tareas, *n, id);

    if (i == -1){
        printf("Numero de ID incorrecto. \n");
            return;
    }

    eliminar_tarea(tareas,i, n);
}