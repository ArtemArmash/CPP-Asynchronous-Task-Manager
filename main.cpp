#include <iostream>
#include <vector>
#include <future>
#include <mutex>
#include <atomic>
#include <thread>
#include <chrono>
#include "functions.hpp"
#include <random>

using namespace WorkFunctions;

std::mutex cout_mutex;
std::mutex tasks_mutex;
std::atomic<bool> exit_flag{false};

int task_id = 1;

int main(void)
{
    // generation random_duration
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distrib(1000, 5000);
    //////////

    std::vector<std::future<std::string>> pending_future;
    std::promise<void> exit_signal_promise;
    std::future<void> exit_signal_future;
    std::thread th(wait_for_exit, std::ref(exit_signal_promise), std::ref(exit_flag), std::ref(cout_mutex), std::ref(pending_future));

    while (!exit_flag.load())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        std::lock_guard<std::mutex> task_mutex(tasks_mutex);
        for (std::vector<std::future<std::string>>::iterator it = pending_future.begin(); it != pending_future.end();)
        {
            if (it->wait_for(std::chrono::seconds(0)) == std::future_status::ready)
            {
                std::lock_guard<std::mutex> guard(cout_mutex);
                std::cout << it->get() << std::endl;
                it = pending_future.erase(it);
            }
            else
            {
                ++it;
            }
        }
        if (pending_future.size() < 5)
        {

            std::this_thread::sleep_for(std::chrono::milliseconds(5000));
            std::string task = "Task #" + std::to_string(task_id++);
            int random_duration = distrib(gen);
            pending_future.emplace_back(std::async(std::launch::async, worker_task, task, random_duration));
        }
    }
    th.join();
}
