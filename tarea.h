#ifndef TAREA_H
#define TAREA_H

#include <stdbool.h>
#include <stdlib.h>
#include "database.h"

typedef struct {
    int id;
    char nombre[15];
    char descripcion[255];
    bool completada;
    bool autoeliminar;
} Tarea;

void agregar_tarea(Tarea tareas[], int *n, sqlite3 *db);
void mostrar_tareas(Tarea tareas[], int *n);
void completar_tarea(Tarea tareas[], int *n, sqlite3 *db);
void eliminar_tarea_any(Tarea tareas[], int *n);

#endif