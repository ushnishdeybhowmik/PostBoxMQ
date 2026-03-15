#pragma once
#include <thread>
#include <functional>
#include "PubSubBus.hpp"
#include <atomic>

template<typename T>
class PostBoxMQ {
    private:
    PubSubBus<T> bus;
    std::vector<std::thread> workers;
    std::atomic<bool>running{true};

    public:
    PostBoxMQ() = default;
    ~PostBoxMQ(){

        stop();

        for(auto& thread: workers){
            if(thread.joinable()){
                thread.join();
            }
        }
    }

    void consumer(std::string topic, std::function<void(T)> callback){
        auto queue = bus.subscribe(topic);
        
        auto inner_consumer = [this, queue, callback](){
            while(running){
                T value;
                if(!queue->pop(value)){
                    break;
                }
                callback(value);
            }
        };

        workers.push_back(std::thread(inner_consumer));

    }

    void publish(const std::string topic, const T value){
        bus.publish(topic, value);
    }

    void stop(){
        running = false;
        bus.stop();
    }

    void wait(){

        for(auto &t : workers){
            if(t.joinable())
                t.join();
        }
    }

    int getTotalConsumers(){
        return workers.size();
    }
};

