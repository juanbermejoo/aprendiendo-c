#include "database.h"
#include <stdio.h>


int conectar_db(sqlite3 **db){
    int rc = sqlite3_open("tareas.db",db);

    if (rc != SQLITE_OK){
        printf("Error al abrir la base de datos: %s\n",
               sqlite3_errmsg(*db));

        sqlite3_close(*db);
        *db = NULL;
    }
    return rc;
}

int crear_tabla(sqlite3 *db){
    const char *sql=
        "CREATE TABLE IF NOT EXISTS tareas("
        "id INTEGER PRIMARY KEY AUTONCREMENT,"
        "nombre TEXT NOT NULL,"
        "descripcion TEXT NOT NULL,"
        "completada INTEGER NOT NULL DEAFAULT 0,"
        "autoeliminar INTEGER NOT NULL DEFAULT 0"
        ");";
        
        int rc = sqlite3_exec(db, sql, NULL, NULL, NULL);
        return rc;
}