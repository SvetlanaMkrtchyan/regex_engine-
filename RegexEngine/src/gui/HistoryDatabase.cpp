#include "HistoryDatabase.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

bool HistoryDatabase::open(const QString& filePath)
{
    if (QSqlDatabase::contains("regex_history"))
    {
        db_ = QSqlDatabase::database("regex_history");
    }
    else
    {
        db_ = QSqlDatabase::addDatabase("QSQLITE", "regex_history");
    }

    db_.setDatabaseName(filePath);
    if (!db_.open())
    {
        lastError_ = db_.lastError().text();
        return false;
    }

    return createTable();
}

bool HistoryDatabase::createTable()
{
    QSqlQuery query(db_);
    const bool ok = query.exec(
        "CREATE TABLE IF NOT EXISTS history ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "regex TEXT NOT NULL,"
        "test_text TEXT,"
        "is_valid INTEGER NOT NULL,"
        "matched INTEGER NOT NULL,"
        "error TEXT,"
        "created_at TEXT NOT NULL"
        ")");

    if (!ok)
    {
        lastError_ = query.lastError().text();
    }
    return ok;
}

bool HistoryDatabase::add(const HistoryRecord& record)
{
    QSqlQuery query(db_);
    query.prepare(
        "INSERT INTO history (regex, test_text, is_valid, matched, error, created_at) "
        "VALUES (?, ?, ?, ?, ?, datetime('now', 'localtime'))");
    query.addBindValue(record.regex);
    query.addBindValue(record.testText);
    query.addBindValue(record.valid ? 1 : 0);
    query.addBindValue(record.matched);
    query.addBindValue(record.error);

    if (!query.exec())
    {
        lastError_ = query.lastError().text();
        return false;
    }
    return true;
}

QVector<HistoryRecord> HistoryDatabase::loadAll() const
{
    QVector<HistoryRecord> records;
    QSqlQuery query(db_);
    query.exec("SELECT id, regex, test_text, is_valid, matched, error, created_at "
               "FROM history ORDER BY id DESC");

    while (query.next())
    {
        HistoryRecord record;
        record.id = query.value(0).toInt();
        record.regex = query.value(1).toString();
        record.testText = query.value(2).toString();
        record.valid = query.value(3).toInt() != 0;
        record.matched = query.value(4).toInt();
        record.error = query.value(5).toString();
        record.createdAt = query.value(6).toString();
        records.push_back(record);
    }

    return records;
}

bool HistoryDatabase::remove(int id)
{
    QSqlQuery query(db_);
    query.prepare("DELETE FROM history WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec())
    {
        lastError_ = query.lastError().text();
        return false;
    }
    return true;
}

bool HistoryDatabase::clear()
{
    QSqlQuery query(db_);
    if (!query.exec("DELETE FROM history"))
    {
        lastError_ = query.lastError().text();
        return false;
    }
    return true;
}

QString HistoryDatabase::lastError() const
{
    return lastError_;
}
