#ifndef TAREA_H
#define TAREA_H

#include <stdbool.h>

typedef struct {
    char nombre[20];
    int id;
    bool completada;
    bool autoeliminar;
} Tarea;

void agregar_tarea(Tarea tareas[], int *n);
void mostrar_tareas(Tarea tareas[], int *n);
void completar_tarea(Tarea tareas[], int *n);
void eliminar_tarea_any(Tarea tareas[], int *n);

#endif