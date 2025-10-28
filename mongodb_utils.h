#ifndef MONGODB_UTILS_H
#define MONGODB_UTILS_H
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/array.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <mongocxx/exception/exception.hpp>
#include <qdebug.h>
#include <qobject.h>


using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::array;
using namespace std::chrono_literals;
namespace mongodatabase {
//timeseries коллекция
//схема для валидации не поддерживается (
const bsoncxx::document::value create_options = make_document(
    kvp("timeseries", make_document(
                          kvp("timeField", "timestamp"),
                          kvp("metaField", "session_metadata"), // <-- Use a metaField to group data
                          kvp("granularity", "hours")
                          ))
    );

// const bsoncxx::document::value current_session_options = make_document(
//     kvp("validator", make_document(
//                          kvp("$jsonSchema", current_session_schema.view())
//                          ))
//     );

//adc_data_object
struct DataObject {
    int packet_number;
    int chan_num;
    double TS;
    double sync_TS;
    double dtS;
    std::vector<double> packet_arr;
    //placeholder конструктор, который используется исключительно в processAllData() в mongo_handler
    //там передается указатель этого объекта, в который пишется информация
    DataObject() = default;
};

// inline bsoncxx::document::value writable_doc(DataObject *data){
//     try{
//     auto array_builder = bsoncxx::builder::basic::array{};
//     for (const auto &p : data->packet_arr){
//         array_builder.append(p);
//     }

//     //мб стоит сразу хранить в формате chorono внутри класса

//     auto ts = std::chrono::milliseconds(static_cast<int64_t>(data->TS));
//     auto sts = std::chrono::milliseconds(static_cast<int64_t>(data->sync_TS));
//     auto td= std::chrono::milliseconds(static_cast<int64_t>(data->dtS));

//     //или вообще в этом формате
//     bsoncxx::types::b_date timestamp(ts);
//     bsoncxx::types::b_date sync_timestamp(sts);
//     bsoncxx::types::b_date time_diff(td);

//     bsoncxx::document::value doc = make_document(
//         kvp("PacketNumber",data->packet_number),
//         kvp("Channel",data->chan_num),
//         kvp("Timestamp",timestamp),
//         kvp("SyncTimestamp",sync_timestamp),
//         kvp("TimeDiff",time_diff),
//         kvp("SampleData",array_builder.extract())
//         );

//     } catch (const mongocxx::exception& e){
//         qDebug() << "Database error:" << e.what();

//     }

// }
}





#endif // MONGODB_UTILS_H
