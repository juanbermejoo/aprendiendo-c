#ifndef DATABASE_H
#define DATABASE_H

#include "tarea.h"

#include <sqlite3.h>

int conectar_db(sqlite3 **db);

int crear_tabla(sqlite3 *db);

int agregar(sqlite3 *db, 
    int id, 
    char nombre[], 
    char descripcion[], 
    int completada, 
    int autoeliminar);

int select_count(sqlite3 *db);

int asignar_tareas(sqlite3 *db, Tarea tareas[]);

#endif