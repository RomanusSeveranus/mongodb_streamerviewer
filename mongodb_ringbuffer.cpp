#include "mongodb_ringbuffer.h"

template<typename T>
mongodatabase::mongodb_ringbuffer<T>::mongodb_ringbuffer(size_t capacity)
    : _buffer(capacity), _capacity(capacity){}

template<typename T>
bool mongodatabase::mongodb_ringbuffer<T>::push(const T &data){
    const auto current_head = _head.load(std::memory_order_relaxed);
    const auto next_head = (current_head + 1) % _capacity;
    if (next_head == _tail.load(std::memory_order_acquire)) {
        return false;
    }
    _buffer[current_head] = data;
    _head.store(next_head, std::memory_order_release);
    return true;
}

template<typename T>
bool mongodatabase::mongodb_ringbuffer<T>::pop(T &data) {
    const auto current_tail = _tail.load(std::memory_order_relaxed);
    if (current_tail == _head.load(std::memory_order_acquire)) {
        return false;
    }

    data = _buffer[current_tail]; //modify the outside value by reference
    _tail.store((current_tail + 1) % _capacity, std::memory_order_release);
    return true;
}

template<typename T>
size_t mongodatabase::mongodb_ringbuffer<T>::size_approx() const {
    const auto head = _head.load(std::memory_order_relaxed);
    const auto tail = _tail.load(std::memory_order_relaxed);
    return (head >= tail) ? (head - tail) : (_capacity - tail + head);
}



mongodatabase::q_ring_buffer::q_ring_buffer(size_t capacity, QObject *parent)
    : QObject(parent), _buffer(std::make_shared<ringbuffer>(capacity)) {
    qDebug()<<"buffer ready";
}

bool mongodatabase::q_ring_buffer::push(const DataObject &data)
{
    qDebug()<<"push()";
    bool result = _buffer->push(data);
    if (result && _buffer->size_approx() >= _almostFullThreshold){
        auto i = _buffer->size_approx();
        qDebug()<<"almost full "<<i;
        // emit bufferAlmostFull();
    }
    return result;
}

bool mongodatabase::q_ring_buffer::pop(DataObject &data)
{
    qDebug()<<"pop()";
    return _buffer->pop(data);
}

size_t mongodatabase::q_ring_buffer::size_approx() const
{
    return _buffer->size_approx();
}


