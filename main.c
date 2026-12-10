
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "tarea.h"
#include "database.h"

int main(void) {

    sqlite3 *db = NULL;

    int rc = conectar_db(&db);

    if (rc != SQLITE_OK){
        printf("No se ha podido abrir correctamente la database.\n");
        return 1;
    }

    rc = crear_tabla(db);

    printf("%d", rc);


    int n_tareas = 0;
    int opt;
    bool seguir = true;
    
    while (seguir) {
        
        n_tareas = select_count(db);

        Tarea *tareas = malloc(n_tareas > 0 ? n_tareas * sizeof(Tarea) : sizeof(Tarea));

        if (tareas == NULL) {
            printf("Error reservando memoria\n");
            return 1;
        }
        
        rc = asignar_tareas(db, tareas);

        if (rc != SQLITE_DONE){
            /*Error*/
        }

        printf("\n========== GESTOR DE TAREAS ==========\n");
        printf("1. Anadir tarea\n");
        printf("2. Ver tareas\n");
        printf("3. Completar tarea\n");
        printf("4. Eliminar tarea\n");
        printf("5. Salir\n");
        printf("======================================\n");

        // Validar la entrada del usuario
        while (1) {
            
            printf("Introduce una opcion: ");

            int resultado = scanf("%d", &opt);

            if (resultado == 1) {
                break;
            }

            if (resultado == EOF) {
                return 0;
            }

            printf("Introduce un numero valido.\n");

            // Limpiar el buffer de entrada
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
        }



        // Ejecutar la opcion seleccionada
        switch (opt) {

            case 1:
                agregar_tarea(tareas, &n_tareas, db);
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
                printf("Cerrando gestor de tareas...\n");
                sqlite3_close(db);  
                db = NULL;          
                seguir = false;
                break;

            default:
                printf("Opcion no valida. Selecciona entre 1 y 5.\n");
                break;
        }

        free(tareas);
    }

    return 0;
}
