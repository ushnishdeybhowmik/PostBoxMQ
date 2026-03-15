#include <iostream>
#include <thread>
#include <functional>
#include <core/PostBoxMQ.hpp>
#include <cstring>

// void producer(PubSubBus<int>& bus, std::string topic)
// {
//     for(int i=0;i<10;i++)
//     {
//         bus.publish(topic, i);

//         std::this_thread::sleep_for(std::chrono::milliseconds(500));
//     }
// }

// void consumer(std::shared_ptr<MessageQueue<int>> queue, std::string name)
// {
//     while(true)
//     {
//         int value = queue->pop();

//         std::cout << name << " received " << value << std::endl;
//     }
// }

int main()
{
    PostBoxMQ<int> mq;
    std::vector<int> num_list;

    mq.consumer("numbers", [&num_list](int v){
        std::cout <<  v << " recieved" << std::endl;
        num_list.push_back(v*2);
    });

    for(int i = 0; i < 10; i++){
        mq.publish("numbers", i);
    }

    std::this_thread::sleep_for(std::chrono::seconds(1));
    return 0;
}