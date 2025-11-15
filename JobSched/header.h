#pragma once
#include <iostream>
#include <functional>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>


struct Task {
    std::function<void()> fn;
    int priority;
    std::string desc;
};

template<typename T>
class BlockingQueue
{
public:
    void push(T item);
    std::optional<T> pop();
    void shutdown();
private:
    std::queue<T> q;
    std::mutex m;
    std::condition_variable cv;
    bool stopping = false;
};

template<typename T>
void BlockingQueue<T>::push(T item) {
    std::lock_guard<std::mutex> lock(m);
    q.push(std::move(item));

    cv.notify_one();
};

template<typename T>
std::optional<T> BlockingQueue<T>::pop() {
    std::unique_lock<std::mutex> lock(m);
    cv.wait(lock, [this] {
        return stopping || !q.empty();
        });

    if (stopping && q.empty()) {
        std::cout << "Returning nullopt\n";
        return std::nullopt;
    }

    T value = std::move(q.front());
    q.pop();
    std::cout << "Returning a task\n";
    return value;
}

template<typename T>
void BlockingQueue<T>::shutdown() {
    {
        std::lock_guard<std::mutex> lock(m);
        stopping = true;
    }

    cv.notify_all();
}

class ThreadPool
{
public:
    ThreadPool(int threads){
        for (int i = 0; i < threads; i++)
        {
            std::thread th;
            workers.emplace_back([this] {workerLoop(); });
        }
    };
    ~ThreadPool() { shutdown(); };
    void submit(Task t)
    {
        taskQueue.push(std::move(t));
    };
    void shutdown()
    {
        taskQueue.shutdown();

        for (auto& w : workers)
        {
            if (w.joinable())
                w.join();
        }
    };
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

private:
   std::vector<std::thread> workers;
   BlockingQueue<Task> taskQueue;
   void workerLoop() {
       while (true) {
           auto taskOpt = taskQueue.pop();
           if (!taskOpt) {
               std::cout << "Worker" << std::this_thread::get_id() << " exiting.\n";
               break;
           }
           
           std::cout << "Worker" << std::this_thread::get_id() << " got a task.\n";
           Task t = std::move(*taskOpt);
           std::cout << "Worker" << std::this_thread::get_id() << " about to run.\n";
           
           try {
           t.fn();
           }
           catch (const std::exception& e) {
               std::cerr << "Task threw exception: " << e.what() << "\n";
           }
           catch (...) {
               std::cerr << "Task threw unknown exception.\n";
           }
       }
   }
};