#include <QCoreApplication>
#include <QThread>


//игнор dllimport error, в библиотеке дубликат конструктора client
#include <QDebug>
#include "mongodb_ringbuffer.h"
#include "mongodb_handler.h"
#include "mongodb_utils.h"
#include "data_receiver.h"
#include "mongodb_handler_worker_thread.h"
using namespace mongodatabase;

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    //mongodb instance ОБЯЗАТЕЛЬНО инициируется только один раз и только в самом начале
    mongocxx::instance instance{};

    int readyThreadCount = 0;
    const int totalThreads = 2; // у нас 2 потока

    //ссылка, генерируемая mongodb и название бд
    const std::string uri("mongodb://localhost:27017/?appName=MongoDB+Compass&directConnection=true&serverSelectionTimeoutMS=2000");
    const std::string db_name("TEST");

    QThread receiverThread;
    mongohandler_worker_thread* dbThread = new mongohandler_worker_thread(uri, db_name, nullptr);
    //data_receiver создается с пустым указателем ну буфер, т.к. буфер создается в другом потоке, который передаст информацию о буфере
    data_receiver *receiver = new data_receiver(nullptr, nullptr);


    //отработает когда оба потока запустятся, а объекты в них инициализируются
    auto onAllThreadsReady = [&]() {
        std::vector<double> placeholder_packet{0.1,0.2,0.3,0.4};
        int packet_number{1};
        int chan_num{1};
        double TS{0.1};
        double sync_TS{0.11};
        double dtS{0.2};

        DataObject data{packet_number,chan_num,TS,sync_TS,dtS,placeholder_packet};
        qDebug() << "All threads are fully initialized. Proceeding with connections.";
        for(int i = 0;i<100;i++){
            QMetaObject::invokeMethod(
                receiver,
                "onIncomingData",
                Qt::QueuedConnection,
                Q_ARG(DataObject, data)
                );
            qDebug()<<"data sent "<<i;
        }
    };


    receiver->moveToThread(&receiverThread);

    //clean up подключения
    QObject::connect(&receiverThread, &QThread::finished, receiver, &QObject::deleteLater);
    QObject::connect(&a, &QCoreApplication::aboutToQuit, &receiverThread, &QThread::quit);
    QObject::connect(&a, &QCoreApplication::aboutToQuit, dbThread, &QThread::quit);
    //более элегантного решения проблемы передачи информации о буфере в data_receiver я не нашел
    //лямбда функция ловит сигнал из dbThread когда запускается его run()
    QObject::connect(dbThread, &mongohandler_worker_thread::handlerReady, [&](mongodb_handler* handler, q_ring_buffer* buffer){
        receiver ->setBuffer(buffer);
        // QObject::connect(receiver, &data_receiver::dataReady, handler, &mongodb_handler::processAllData );
        QObject::connect(&a, &QCoreApplication::aboutToQuit, handler, &mongodb_handler::onAppAboutToQuit);
        readyThreadCount++;
        if (readyThreadCount == totalThreads) {
            onAllThreadsReady();
        }
    });

    QObject::connect(&receiverThread, &QThread::started, [&]() {
        qDebug() << "receiverThread started signal received.";
        // Increment the counter and check if both threads are ready
        readyThreadCount++;
        if (readyThreadCount == totalThreads) {
            onAllThreadsReady();
        }
    });
    //запуск потоков
    receiverThread.start();
    dbThread -> start();

    QObject::connect(&a, &QCoreApplication::aboutToQuit, [&]() {
        dbThread->wait();
        receiverThread.wait();
    });
    return a.exec();
}

