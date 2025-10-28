#include "mongodb_handler_worker_thread.h"


mongodatabase::mongohandler_worker_thread::mongohandler_worker_thread( const std::string &uri, const std::string &db_name, QObject *parent)
    : _uri(uri),_db_name(db_name)
{

}
