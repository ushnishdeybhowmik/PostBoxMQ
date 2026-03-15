#pragma once

#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include <mutex>

#include "MessageQueue.hpp"

template<typename T>
class PubSubBus
{
private:

    std::unordered_map<
        std::string,
        std::vector<std::shared_ptr<MessageQueue<T>>>
    > topics;

    std::mutex m;

public:

    std::shared_ptr<MessageQueue<T>> subscribe(const std::string& topic)
    {
        auto queue = std::make_shared<MessageQueue<T>>();

        std::lock_guard<std::mutex> lock(m);

        topics[topic].push_back(queue);

        return queue;
    }

    void publish(const std::string& topic, T value)
    {
        std::lock_guard<std::mutex> lock(m);

        for(auto& q : topics[topic])
        {
            q->push(value);
        }
    }

    void stop(){
        for(auto& [topic, queues] : topics){
            for(auto& q : queues){
                q->stop();
            }
        }
    }
};