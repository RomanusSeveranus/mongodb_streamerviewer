#ifndef MONGODB_HANDLER_WORKER_THREAD_H
#define MONGODB_HANDLER_WORKER_THREAD_H

#include <QObject>
#include <QThread>
#include <qcoreapplication.h>
#include "mongodb_ringbuffer.h"
#include "mongodb_handler.h"

//кастомный поток, в котором живет буфер и mongo_handler
namespace mongodatabase{
    class mongohandler_worker_thread : public QThread{
        Q_OBJECT
    public:
        explicit mongohandler_worker_thread( const std::string& uri, const std::string& db_name, QObject* parent = nullptr);

    signals:
        //сигнал для передачи данных о handler и буфере в main для использования в connect, лучше варианта не нашел
        void handlerReady(mongodb_handler* handler,q_ring_buffer* buffer);
    protected:
        void run() override {
            qDebug()<<"create stuff";
            //инициализация буфера и mongo_handler
            //буфер можно инициализировать в main потоке
            //но если бд будет общаться с другим потоком, вся инициализация должна происходить в нем. это особенности библиотеки
            _buffer = new q_ring_buffer(1024, nullptr);
            _handler = new mongodb_handler(_buffer, _uri, _db_name, nullptr);


            emit handlerReady(_handler,_buffer);
            //connect с QThread для корректного освобождения памяти по завершении работы потока
            //в силу особенностей QT или моего слабого понимания ситуации, стандартная схема с удалением этих объектов через связку их с APP все ломает
            QObject::connect(this, &QThread::finished, _handler, &QObject::deleteLater);
            QObject::connect(this, &QThread::finished, _buffer, &QObject::deleteLater);


            exec();
    };
    private:
        mongodb_handler* _handler;
        q_ring_buffer* _buffer;
        std::string _uri;
        std::string _db_name;
    };
}
#endif // MONGODB_HANDLER_WORKER_THREAD_H
