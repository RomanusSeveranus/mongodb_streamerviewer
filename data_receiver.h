#ifndef DATA_RECEIVER_H
#define DATA_RECEIVER_H

#include <QObject>
#include "mongodb_ringbuffer.h"
#include "mongodb_utils.h"

using namespace mongodatabase;
//класс для отправки данных в буфер
//при отработке onIncomingData отправляет сигнал в mongodb_handler
class data_receiver : public QObject
{
    Q_OBJECT
public:
    explicit data_receiver(q_ring_buffer* buffer,QObject *parent = nullptr);
    void setBuffer(q_ring_buffer* buffer);
signals:
    void dataReady();

public slots:
    void onIncomingData(const DataObject& data);
private:
    q_ring_buffer* _buffer;
};

#endif // DATA_RECEIVER_H
