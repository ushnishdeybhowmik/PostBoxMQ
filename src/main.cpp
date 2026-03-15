#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include "core/PostBoxMQ.hpp"

int main()
{
    PostBoxMQ<int> mq;

    std::atomic<int> received = 0;
    // std::mutex print_lock;
    // 2 consumers
    mq.consumer("numbers", [&](int v){
        // std::lock_guard<std::mutex> lock(print_lock);

        received++;
        // std::cout << "C1 received: " << v << "\n";
    });

    mq.consumer("numbers", [&](int v){
        // std::lock_guard<std::mutex> lock(print_lock);
        received++;
        // std::cout << "C2 received: " << v << "\n";
    });

    // 4 producers
    std::vector<std::thread> producers;

    for(int p = 0; p < 4; p++)
    {
        producers.emplace_back([&, p]{
            for(int i = 0; i < 100; i++)
            {
                mq.publish("numbers", p*1000 + i);
                // std::this_thread::sleep_for(std::chrono::seconds(5));
            }
        });
    }

    for(auto &t : producers)
        t.join();

    mq.stop();
    mq.wait();

    std::cout << "\nTotal received: " << received << std::endl;
}