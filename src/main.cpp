#include <iostream>
#include <thread>
#include <functional>
#include <core/MessageQueue.hpp>
#include <cstring>

void producer(MessageQueue<int>& mq)
{
    for(int i = 0; i < 10; i++)
    {
        std::cout << "Produced: " << i << std::endl;
        mq.push(i);

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

void consumer(MessageQueue<int>& mq, std::string name)
{
    while(true)
    {
        int value = mq.pop();

        std::cout << name << "Consumed: " << value << std::endl;
    }
}

int main()
{
    MessageQueue<int> mq;

    std::thread p1(producer, std::ref(mq));
    std::thread c1(consumer, std::ref(mq), "A");
    std::thread c2(consumer, std::ref(mq), "B");

    p1.join();
    c1.join();
    c2.join();

    return 0;
}