#pragma once

#include <QSqlDatabase>
#include <QString>
#include <QVector>

struct HistoryRecord
{
    int id = 0;
    QString regex;
    QString testText;
    bool valid = false;
    int matched = -1; // -1 = match was not checked, 0 = no, 1 = yes
    QString error;
    QString createdAt;
};

class HistoryDatabase
{
    public:
        bool open(const QString& filePath);
        bool add(const HistoryRecord& record);
        QVector<HistoryRecord> loadAll() const;
        bool remove(int id);
        bool clear();
        QString lastError() const;

    private:
        QSqlDatabase db_;
        QString lastError_;
        bool createTable();
};
