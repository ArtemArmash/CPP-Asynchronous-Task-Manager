#include "functions.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <future>
#include <cstring>
#include <atomic>
#include <vector>

namespace WorkFunctions
{
    void wait_for_exit(std::promise<void> &exit_signal, std::atomic<bool> &exit_flag, std::mutex &lock_mutex, std::vector<std::future<std::string>> &tasks)
    {
        while (true)
        {
            std::string input;
            std::getline(std::cin, input);

            if (input == "status")
            {
                std::lock_guard<std::mutex> guard(lock_mutex);
                std::cout << "Active tasks: " << tasks.size() << std::endl;
            }
            else if (input == "exit")
            {
                exit_flag.store(true);
                exit_signal.set_value();
                break;
            }
        }
    }
    std::string worker_task(std::string task_data, int duration_ms)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));

        return "Task '{" + task_data + "}' completed in {" + std::to_string(duration_ms) + "} ms";
    }
}