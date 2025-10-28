#ifndef MONGODB_HANDLER_H
#define MONGODB_HANDLER_H

#include <QDebug>
#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <bsoncxx/document/value.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/exception/exception.hpp>
#include <mongocxx/model/update_one.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>


#include "mongodb_ringbuffer.h"
#include "mongodb_utils.h"

#include <QObject>
#include <QTimer>
//класс для взаимодействия с БД
namespace mongodatabase{
    class mongodb_handler : public QObject
    {
        Q_OBJECT
    public:
        explicit mongodb_handler(q_ring_buffer* buffer, const std::string& uri, const std::string& db_name, QObject *parent = nullptr);
        //инициализация нового документа(таблицы) для текущей сессии
        void initializeSessionDoc();
        //отправка данных в бд
        void writePacket(DataObject &obj);
        //создание нового session_id
        int getNewSessionID();

        //тестовые функции
        void testDeleteHalf();
        void testWrite();
        mongocxx::database& get_database();
    public slots:
        void processAllData();
        void onAppAboutToQuit();
        void onFlushTimeout();
    private:
        //метод для отработки bulk_write
        bool bulkExecute();
        //указатель буфера, счетчики для кол-ва данных в bulk_write, таймер
        q_ring_buffer* _buffer;
        int _batch_counter = 0;
        int _batch_size = 100;
        QTimer _flush_timer;
        //указатели для работы с бд
        //все переменные из библиотек mongocxx bsoncxx это своего рода указатели, имеют такой же размер как и любой другой указатель
        std::unique_ptr<mongocxx::bulk_write> _current_session_bulk;
        bsoncxx::oid _current_session_doc;
        mongocxx::collection _current_session_collection;
        mongocxx::client _client;
        mongocxx::database _database;
    signals:
    };

}
#endif // MONGODB_HANDLER_H
