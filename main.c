#include <stdio.h>
#include "tarea.h"
#include <stdbool.h>


int main(){

    Tarea tareas[100];

    int n_tareas = 0;
    bool seguir = true;
    
    while (seguir){
        int opt;
        printf("\nOpcion 1: Anadir tarea\tOpcion 2: Ver tareas\tOpcion 3: Completar tarea\tOpcion 4: Eliminar tarea\tOpcion 5: Salir\n\n");
        scanf("%d", &opt);
        if ((opt) != 1 || (opt) != 2 ||(opt) != 3 ||(opt) != 4 ||(opt) != 5 ){
            printf("Introduzca un valor adecuado");
        }
        else{
            switch (opt)
            {
            case 1:
                agregar_tarea(tareas, &n_tareas);
                break;
            case 2:
                mostrar_tareas(tareas, &n_tareas);
                break;
            case 3:
                completar_tarea(tareas, &n_tareas);
                break;
            case 4:
                eliminar_tarea_any(tareas, &n_tareas);
                break;
            case 5:
                seguir = false;
                break;
            default:
                break;
            }
        }
    }
}