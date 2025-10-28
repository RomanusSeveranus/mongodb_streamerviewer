#include "data_receiver.h"


data_receiver::data_receiver(q_ring_buffer *buffer, QObject *parent)
   : _buffer(buffer), QObject{parent}
{}

void data_receiver::setBuffer(q_ring_buffer *buffer)
{
    _buffer = buffer;
}


void data_receiver::onIncomingData(const DataObject &data){
    if ( _buffer->push(data)){
        // qDebug()<<"dataReady()";
        emit dataReady();
    }else{
        qWarning() << "buffer overflow.";
    }
}
