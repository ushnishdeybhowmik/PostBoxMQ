#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>

template<typename T>
class MessageQueue {
private:
    std::queue<T> q;
    std::mutex m;
    std::condition_variable cv;
    bool stopped = false;

public:

    void push(T value) {
        std::unique_lock<std::mutex> lock(m);
        q.push(value);
        cv.notify_one();
    }

    bool pop(T& value) {
        std::unique_lock<std::mutex> lock(m);

        cv.wait(lock, [&]{ return !q.empty() || stopped; });

        if(stopped && q.empty()){
            return false;
        }

        value = q.front();
        q.pop();

        return true;
    }

    void stop(){
        {
            std::lock_guard<std::mutex> lock(m);
            stopped = true;
        }
        cv.notify_all();
    }
};