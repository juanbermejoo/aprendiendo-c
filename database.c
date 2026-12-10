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
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre TEXT NOT NULL,"
        "descripcion TEXT NOT NULL,"
        "completada INTEGER NOT NULL DEFAULT 0,"
        "autoeliminar INTEGER NOT NULL DEFAULT 0"
        ");";
        
        int rc = sqlite3_exec(db, sql, NULL, NULL, NULL);

        if (rc != SQLITE_OK) {
            printf("Error creando tabla: %s\n", sqlite3_errmsg(db));
        }

        return rc;
}

int agregar(sqlite3 *db, 
    int id, char nombre[], 
    char descripcion[], 
    int completada, 
    int autoeliminar
){

    const char *sql =(
        "INSERT INTO tareas (id, nombre, descripcion, completada, autoeliminar)"
        "VALUES ( ? , ? , ? , ? , ? );"
    );

    sqlite3_stmt *stmt;

    sqlite3_prepare_v2(db,sql,-1,&stmt,NULL);

    sqlite3_bind_int(stmt,1,id);
    sqlite3_bind_text(stmt,2,nombre,-1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt,3,descripcion,-1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt,4,completada);
    sqlite3_bind_int(stmt,5,autoeliminar);

    int rc = sqlite3_exec(db, stmt, NULL, NULL, NULL);

    return rc;
}

int select_count(sqlite3 *db){

    int n;
    const char *sql = (
        "SELECT COUNT(*) FROM tareas;"
    );

    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc == SQLITE_OK)
        if (sqlite3_step(stmt) == SQLITE_ROW){
            n = sqlite3_column_int(stmt,0);
        }
    sqlite3_finalize(stmt);
    return n;

}

int asignar_tareas(sqlite3 *db, Tarea tareas[]){
    const char *sql = (
        "SELECT * FROM tareas;"
    );

    sqlite3_stmt *stmt;

    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
        return rc;

    int i = 0;

    while (sqlite3_step(stmt) == SQLITE_ROW){
        tareas[i].id = sqlite3_column_int(stmt,0);
        snprintf(tareas[i].nombre, sizeof(tareas[i].nombre), "%s",(const char *)sqlite3_column_text(stmt, 1));
        snprintf(tareas[i].descripcion, sizeof(tareas[i].descripcion), "%s",(const char *)sqlite3_column_text(stmt, 2));
        tareas[i].completada = sqlite3_column_int(stmt,3);
        tareas[i].autoeliminar = sqlite3_column_int(stmt,4);
        i++;
    }

    sqlite3_finalize(stmt);
    return rc;
}

int sync(sqlite3 *db, Tarea tareas[]){
    int n_tareas = select_count(db);

    tareas = malloc(n_tareas > 0 ? n_tareas * sizeof(Tarea) : sizeof(Tarea));

    if (tareas == NULL) {
        printf("Error reservando memoria\n");
        return 1;
    }
    
    int rc = asignar_tareas(db, tareas);

    if (rc != SQLITE_DONE){
        /*Error*/
    }
}