# TaskMaster: A C++ Asynchronous Task Manager

This project is a simple yet powerful asynchronous task manager written in modern C++. It demonstrates the use of advanced C++ concurrency features to run multiple tasks in the background, collect their results, and manage the application's lifecycle through interactive commands.

## Features

-   **Asynchronous Task Execution:** Uses `std::async` and `std::future` to run tasks in a separate thread from a thread pool, without blocking the main loop.
-   **Concurrent Task Management:** The main loop continuously checks for completed tasks and launches new ones, maintaining a constant workload.
-   **Thread-Safe Operations:** Employs `std::mutex` and `std::lock_guard` to ensure safe access to shared resources like `std::cout` and data containers.
-   **Interactive Control:** A dedicated input thread (`std::thread`) listens for user commands:
    -   `status`: Reports the number of currently active tasks.
    -   `exit`: Signals the main application to shut down gracefully.
-   **Graceful Shutdown:** Uses `std::atomic` and `std::promise` for clean and safe cross-thread signaling to terminate the application.

## Core Concepts Demonstrated

-   C++17 Features
-   Asynchronous Programming (`std::async`, `std::future`)
-   Multithreading (`std::thread`, `std::mutex`, `std::lock_guard`)
-   Thread Synchronization and Signaling (`std::promise`, `std::atomic`)
-   Modern C++ STL (`std::vector`, RAII patterns)

## How to Build and Run

This project uses CMake.

```bash
# Clone the repository
git clone [URL_ТВОЕГО_РЕПОЗИТОРИЯ]
cd TaskMaster

# Configure and build with CMake
cmake -B build
cmake --build build

# Run the application
./build/TaskMaster