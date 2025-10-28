#ifndef DATABASE_BUFFER_H
#define DATABASE_BUFFER_H

#include <QObject>

class DatabaseBuffer : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseBuffer(QObject *parent = nullptr);

signals:
};

#endif // DATABASE_BUFFER_H
