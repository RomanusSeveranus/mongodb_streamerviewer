#ifndef MONGODB_RINGBUFFER_H
#define MONGODB_RINGBUFFER_H

#include <vector>
#include <atomic>
#include <stdexcept>
#include "mongodb_utils.h"

namespace mongodatabase {
//template класс для кольцеового буфера с минимумо лишего функционала
template <typename T>
class mongodb_ringbuffer
{
public:
    explicit mongodb_ringbuffer(size_t capacity);;
    bool push(const T& data);

    bool pop(T& data);
    size_t size_approx() const;


private:
    std::vector<T> _buffer;
    const size_t _capacity;
    std::atomic<size_t> _head = 0;
    std::atomic<size_t> _tail = 0;

};

//QObject наследник с расширенным функционалом для использования сигналов
using ringbuffer = mongodb_ringbuffer<DataObject>;

class q_ring_buffer : public QObject {
    Q_OBJECT
public:
    explicit q_ring_buffer (size_t capacity, QObject* parent = nullptr);

    bool push(const DataObject& data);
    bool pop(DataObject& data);
    size_t size_approx() const;

signals:
    void bufferAlmostFull();

private:
    std::shared_ptr<ringbuffer> _buffer;
    size_t _capacity;
    size_t _almostFullThreshold;
};

}

#endif // MONGODB_RINGBUFFER_H
