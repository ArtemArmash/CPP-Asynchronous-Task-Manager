#pragma once
#include <string>
#include <atomic>
#include <future>
#include <mutex>
#include <vector>
namespace WorkFunctions
{

    void wait_for_exit(std::promise<void> &exit_signal, std::atomic<bool> &exit_flag, std::mutex &lock_guard, std::vector<std::future<std::string>> &tasks);
    std::string worker_task(std::string task_data, int duration_ms);

}