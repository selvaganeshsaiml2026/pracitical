
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <chrono>
using namespace std;

queue<int> buffer;
mutex mtx;
condition_variable cv;

int MAX_ITEMS;
int DELAY;

atomic<int> producedCount(0);
atomic<bool> finished(false);

// Producer function
void producer()
{
    for (int i = 1; i <= MAX_ITEMS; i++)
    {
        this_thread::sleep_for(
            chrono::milliseconds(DELAY));

        {
            lock_guard<mutex> lock(mtx);

            buffer.push(i);
            producedCount++;

            cout << "Produced: " << i << endl;
        }

        cv.notify_one();
    }

    finished = true;
    cv.notify_all();
}

// Consumer function
void consumer()
{
    while (true)
    {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, []
        {
            return !buffer.empty() || finished;
        });

        if (buffer.empty() && finished)
            break;

        int item = buffer.front();
        buffer.pop();

        lock.unlock();

        cout << "Consumed: " << item << endl;
    }
}

int main()
{
    // Getting input from user
    cout << "Enter the number of items to produce: ";
    cin >> MAX_ITEMS;

    cout << "Enter delay time in milliseconds: ";
    cin >> DELAY;

    if (MAX_ITEMS <= 0 || DELAY < 0)
    {
        cout << "Invalid input!" << endl;
        return 1;
    }

    cout << "\nProducer-Consumer System Started\n"
         << endl;

    // Creating threads
    thread producerThread(producer);
    thread consumerThread(consumer);

    // Waiting for threads to finish
    producerThread.join();
    consumerThread.join();

    cout << "\nTotal Items Produced: "
         << producedCount << endl;

    cout << "Producer-Consumer System Completed"
         << endl;

    return 0;
}
