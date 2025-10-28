#include "mongodb_handler.h"
using namespace mongodatabase;

mongodb_handler::mongodb_handler(q_ring_buffer *buffer, const std::string& uri, const std::string& db_name, QObject *parent)
{
    //конструктор
    try{
        _buffer = buffer;
        _client = mongocxx::uri{uri};
        _database = _client[db_name];
        std::string collection_name = "sessions";
        bool exists = false;
        for (const auto& col : _database.list_collection_names()) {
            if (col == collection_name) {
                exists = true;
                break;
            }
        }

        if (!exists) {
            _current_session_collection = _database.create_collection(collection_name, create_options.view());
            qDebug()<<"created new collection";
        }
        _current_session_collection = _database[collection_name];
        // write_concern который форсит удачный ответ от бд только когда все данные были записаны на диск
        // mongocxx::write_concern wc;
        // wc.acknowledge_level(mongocxx::write_concern::level::k_acknowledged);
        // wc.journal(true); //эта опция
        _current_session_bulk = std::make_unique<mongocxx::bulk_write>(_current_session_collection.create_bulk_write());
        _batch_size = 256;
        _flush_timer.setInterval(100); // 500 ms
        _flush_timer.start();
        _flush_timer.setSingleShot(false);
        QObject::connect(&_flush_timer, &QTimer::timeout, this, &mongodb_handler::processAllData);
        qDebug() << "init database connection";

    } catch (const mongocxx::exception& e){
        qDebug() << "Database error:" << e.what();
    }
}

// int mongodb_handler::getNewSessionID()
// {
//     auto opts = mongocxx::options::find{};
//     int value = 1;
//     opts.sort(bsoncxx::builder::stream::document{} << "_id" << -1 << bsoncxx::builder::stream::finalize);
//     opts.limit(1);
//     auto cursor = _current_session_collection.find({}, opts);
//     for (auto&& doc : cursor) {
//         auto elem = doc["session_id"];
//         value = elem.get_int32().value;
//         return value + 1;
//     }
//     return value;
// }

// void mongodb_handler::initializeSessionDoc()
// {
//     mongocxx::options::insert opts;
//     opts.bypass_document_validation(true);
//     int session_id = getNewSessionID();
//     // auto doc = make_document(
//     //     kvp("session_id", session_id ),
//     //     kvp("packets", array{})
//     //     );
//     // auto result = _current_session_collection.insert_one(doc.view(),opts);
//     // if (result && result->inserted_id().type() == bsoncxx::type::k_oid) {
//     //     _current_session_doc = result->inserted_id().get_oid().value;
//     //     qDebug()<<"document ready";
//     // }
// }

// auto query_filter = make_document(kvp("_id", id));
// auto update_doc = make_document(kvp("$set", make_document(kvp("field", "new value"))));
// auto update_result = collection.update_one(query_filter.view(), update_doc.view());


mongocxx::database &mongodb_handler::get_database()
{
    return _database;
}

//парсит входящий data object, создает update_model и добавляет ее в bulk_write
void mongodb_handler::writePacket(DataObject &data)
{
    try{
        auto array_builder = bsoncxx::builder::basic::array{};
        for (const auto &p : data.packet_arr){
            array_builder.append(p);
        }
        auto now = std::chrono::system_clock::now();
        auto packet = make_document(
            kvp("timestamp", bsoncxx::types::b_date{now}),
            kvp("session_metadata", make_document(
                                        kvp("session_id", 1)
                                        )),
            kvp("PacketNumber",data.packet_number),
            kvp("Channel",data.chan_num),
            kvp("TS",data.TS),
            kvp("SyncTS",data.sync_TS),
            kvp("dTS",data.dtS),
            kvp("SampleData",array_builder.extract())
            );
        // current_session_collection.update_one(query_filter.view(), update_doc.view());
        mongocxx::model::insert_one insert_op {packet.view()};

        qDebug()<<"append";

        _current_session_bulk->append(insert_op);
    } catch (const mongocxx::exception& e){
        qDebug() << "Database error:" << e.what();
    }
}

//создает пустой объект data и использует его референс дял получения дапнных из буфера через pop()
//по достижении 3 секунд таймера или 100 записей в сетчике отрабатывает bulk_write
void mongodb_handler::processAllData() {
    qDebug()<<"processAllData() _flush_timer timeout";
    DataObject data;

    //drain buffer into bulk_write
    //if gets to 100 bulkExecute();
    while (_buffer->pop(data)) {
        qDebug() << "Processing data from buffer:";
        writePacket(data);
        _batch_counter++;
        qDebug()<<" "<<_batch_counter;
        if(_batch_counter >= _batch_size){
            qDebug()<<"batch_size limit reached, flushing";
            auto result = bulkExecute();
            _batch_counter = 0;
        }
    }
    qDebug()<<"buffer is empty, checking if _batch_counter is not empty";
    //если таймер остановился, но 100 записей так и не набралось, отрабатывает текущий bulk_write
    //проверка timer.isActive не нужна
    //т.к. QTimer перезапускается только после того, как слот отработал
    if (_batch_counter > 0) {
        qDebug()<<"batch_size limit not reached, flush_timer end";
        _batch_counter = 0;
        auto result = bulkExecute();    
    }

}

//слот для завершения приложения
void mongodb_handler::onAppAboutToQuit()
{
    qDebug() << "onAppAboutToQuit()";
    DataObject data;
    while (_buffer->pop(data)) {  
        writePacket(data);
        _batch_counter++;
    }
    if(_batch_counter > 0){
        auto result = bulkExecute();
    }
}

void mongodb_handler::onFlushTimeout()
{
    qDebug() << "onFlushTimeout()";
    if(_batch_size > 0){
       auto result =  bulkExecute();
    }

}

//отработка bulk_write
//bulk_write обязательно должен быть переинициализирован перед дальнейшим использованием
bool mongodb_handler::bulkExecute()
{
    try {
        auto result = _current_session_bulk->execute();
        if (result) {
            _current_session_bulk = std::make_unique<mongocxx::bulk_write>(_current_session_collection.create_bulk_write());
            qDebug()<<"bulkExecute()";
            return true;
        }
    } catch( const mongocxx::exception &e){
        qCritical() << "Bulk operationm failed: " << e.what();
        return false;
    }
}






















//testing stuff

void mongodb_handler::testWrite()
{
    try{
        const size_t four_megabytes = 4 * 1024 * 1024;
        std::string large_string;
        large_string.resize(four_megabytes, 'B');
        auto query_filter = make_document(kvp("_id", _current_session_doc));
        auto update_doc = make_document(
            kvp("$push", make_document(
                             kvp("packets", large_string))
                ));
        int i = 0;
        while(i < 100){
            _current_session_collection.update_one(query_filter.view(), update_doc.view());
            qDebug()<<"testwrite";
            i++;
        }

    } catch (const mongocxx::exception &e){
        qDebug() << "Database error:" << e.what();
    }
}




void mongodb_handler::testDeleteHalf()
{
    qDebug()<<"test delete";
    auto coll = _database["test"];
    int total_count = coll.count_documents({});
    int half_count = total_count / 2;
    auto cursor = coll.find({}, mongocxx::options::find{}.limit(half_count));
    bsoncxx::builder::basic::array id_array;
    for (auto&& doc : cursor) {
        id_array.append(doc["_id"].get_value());
    }
    auto filter = bsoncxx::builder::basic::make_document(
        bsoncxx::builder::basic::kvp("_id",
                                     bsoncxx::builder::basic::make_document(
                                         bsoncxx::builder::basic::kvp("$in", id_array.view()))
                                     )
        );
    coll.delete_many(filter.view());
    qDebug()<<"delete half";
}

