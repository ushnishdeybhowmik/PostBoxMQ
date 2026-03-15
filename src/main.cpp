#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include "core/PostBoxMQ.hpp"

int main()
{
    PostBoxMQ<int> mq;

    std::atomic<int> received = 0;

    // 2 consumers
    mq.consumer("numbers", [&](int v){
        received++;
    });

    mq.consumer("numbers", [&](int v){
        received++;
    });

    // 4 producers
    std::vector<std::thread> producers;

    for(int p = 0; p < 4; p++)
    {
        producers.emplace_back([&, p]{
            for(int i = 0; i < 100; i++)
            {
                mq.publish("numbers", p*1000 + i);
            }
        });
    }

    for(auto &t : producers)
        t.join();

    mq.stop();
    mq.wait();

    std::cout << "\nTotal received: " << received << std::endl;
}