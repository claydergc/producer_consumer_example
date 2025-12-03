#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
#include <queue>
#include <condition_variable>

std::mutex mtx;
std::condition_variable cv;
std::queue<int> buffer;
bool finished = false;

void producer() {
    for (int i = 0; i < 15; ++i) {
        std::this_thread::sleep_for(std::chrono::microseconds(1)); // Simulate work
        {
          std::unique_lock<std::mutex> lock(mtx);
          buffer.push(i);
        }
        std::cout<<"Producer produced "<<i<<"\n";
        cv.notify_one();
    }
    
    {
        std::lock_guard<std::mutex> lock(mtx);
        finished = true;
    }
    cv.notify_one();  // wake consumer in case it's waiting on an empty buffer
}

void consumer() {
    
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { 
            return !buffer.empty() || finished; 
        });

        if (!buffer.empty()) {
            int data = buffer.front();
            buffer.pop();
            std::cout << "Consumer consumed " << data << "\n";
        } else if (finished) {
            break;
        }
    }
}

int main() {
    std::thread t1(producer);
    std::thread t2(consumer);

    t1.join();
    t2.join();

    return 0;
}

