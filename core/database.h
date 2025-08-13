#ifndef DATABASE_H
#define DATABASE_H

#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QLibrary>
#include <QDebug>

static bool testPlugin()
{
    QLibrary sqliteLib("/home/lucy/MEGA/QT5/ammit/lib/SQLite/libqsqlite.so");

    if(sqliteLib.load())
    {
        qInfo() << "Loaded the plugin!";
        return true;
    }
    QLibrary sqliteLib2("/home/azazel/MEGA/QT5/ammit/lib/SQLite/libqsqlite.so");

    if(sqliteLib2.load())
    {
        qInfo() << "Loaded the plugin!";
        return true;
    }

    qInfo() << sqliteLib.errorString();
    QMessageBox::critical(nullptr, QObject::tr("Cannot open database"),
                          sqliteLib.errorString(), QMessageBox::Cancel);
    return false;

}

static bool createConnection()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(":memory:");
    if (!db.open()) {
        QMessageBox::critical(nullptr, QObject::tr("Cannot open database"),
            QObject::tr("Unable to establish a database connection.\n"
                        "This example needs SQLite support. Please read "
                        "the Qt SQL driver documentation for information how "
                        "to build it.\n\n"
                        "Click Cancel to exit."), QMessageBox::Cancel);
        qInfo() << db.lastError();
        return false;
    }

    QSqlQuery query;

    query.exec("create table methods (id int primary key, "
                                     "method varchar(40), "
                                     "property int)");

    query.exec("insert into methods values(0, '<all>', 0)");
    query.exec("insert into methods values(1, 'MBAR',  2)");
    query.exec("insert into methods values(2, 'WHAM',  1)");


    query.exec("create table modules (moduleid int primary key, "
               "title varchar(50), "
               "methodid int,"
               "status int)");

    /*
    query.exec("insert into modules values(1, 'GRAPH 1', 1, 3)");
    query.exec("insert into modules values(2, 'GRAPH 2', 1, 5)");
    query.exec("insert into modules values(3, 'GRAPH 3', 2, 0)");
    query.exec("insert into modules values(4, 'GRAPH 4', 2, 0)");
    query.exec("insert into modules values(5, 'GRAPH 5', 2, 0)");
    query.exec("insert into modules values(6, 'GRAPH 6', 1, 0)");
    query.exec("insert into modules values(7, 'GRAPH 7', 1, 0)");
    query.exec("insert into modules values(8, 'GRAPH 8', 2, 0)");
    query.exec("insert into modules values(9, 'GRAPH 9', 1, 0)");
    query.exec("insert into modules values(10, 'GRAPH 1', 1, 3)");
    query.exec("insert into modules values(11, 'GRAPH 1', 1, 3)");
    query.exec("insert into modules values(12, 'GRAPH 2', 1, 5)");
    query.exec("insert into modules values(13, 'GRAPH 3', 2, 0)");
    query.exec("insert into modules values(14, 'GRAPH 4', 2, 0)");
    query.exec("insert into modules values(15, 'GRAPH 5', 2, 0)");
    query.exec("insert into modules values(16, 'GRAPH 6', 1, 0)");
    query.exec("insert into modules values(17, 'GRAPH 7', 1, 0)");
    query.exec("insert into modules values(18, 'GRAPH 8', 2, 0)");
    query.exec("insert into modules values(19, 'GRAPH 9', 1, 0)");
    query.exec("insert into modules values(20, 'GRAPH 1', 1, 3)");
    query.exec("insert into modules values(21, 'GRAPH 1', 1, 3)");
    query.exec("insert into modules values(22, 'GRAPH 2', 1, 5)");
    query.exec("insert into modules values(23, 'GRAPH 3', 2, 0)");
    query.exec("insert into modules values(24, 'GRAPH 4', 2, 0)");
    query.exec("insert into modules values(25, 'GRAPH 5', 2, 0)");
    query.exec("insert into modules values(26, 'GRAPH 6', 1, 0)");
    query.exec("insert into modules values(27, 'GRAPH 7', 1, 0)");
    query.exec("insert into modules values(28, 'GRAPH 8', 2, 0)");
    query.exec("insert into modules values(29, 'GRAPH 9', 1, 0)");
*/


    return true;
}

#endif // DATABASE_H
