#ifndef DATABASE_H
#define DATABASE_H


#include <sqlite3.h>
#include <stddef.h>

int conectar_db(sqlite3 **db);

int crear_tabla(sqlite3 *db);

#endif