#include "database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

bool Database::connect() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("trains.db");

    if (!db.open()) {
        qDebug() << "Ошибка подключения:"
                 << db.lastError().text();
        return false;
    }

    return createTables();
}

bool Database::createTables() {
    QSqlQuery query;

    QString sql = R"(
        CREATE TABLE IF NOT EXISTS trains (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            number INTEGER NOT NULL,
            departure TEXT NOT NULL,
            destination TEXT NOT NULL,
            date TEXT NOT NULL,
            departure_time TEXT NOT NULL,
            arrival_time TEXT NOT NULL,
            price REAL NOT NULL
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << query.lastError().text();
        return false;
    }

    return true;
}
