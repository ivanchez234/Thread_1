#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include <string>
#include <windows.h>

void add_vectors(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& result, int start_idx, int end_idx) {
    for (int i = start_idx; i < end_idx; ++i) {
        result[i] = a[i] + b[i];
    }
}

double run_experiment(int num_threads, int size) {
    std::vector<int> a(size, 1);
    std::vector<int> b(size, 2); 
    std::vector<int> result(size, 0);

    std::vector<std::thread> threads;
    
    int chunk_size = size / num_threads;

    auto start_time = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < num_threads; ++i) {
        int start_idx = i * chunk_size;
        
        int end_idx = (i == num_threads - 1) ? size : (i + 1) * chunk_size;
        
        threads.emplace_back(add_vectors, std::ref(a), std::ref(b), std::ref(result), start_idx, end_idx);
    }

    for (auto& t : threads) {
        t.join();
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end_time - start_time;
    
    return duration.count();
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    unsigned int hardware_cores = std::thread::hardware_concurrency();
    std::cout << "Количество аппаратных ядер - " << hardware_cores << "\n\n";

    std::vector<int> sizes = {1000, 10000, 100000, 1000000};
    std::vector<int> threads_count = {1, 2, 4, 8, 16};

    std::cout << std::left << std::setw(14) << " ";
    for (int size : sizes) {
        std::cout << std::left << std::setw(15) << size;
    }
    std::cout << "\n";

    for (int tc : threads_count) {
        std::string row_label = std::to_string(tc) + " потоков";
        std::cout << std::left << std::setw(14) << row_label;
        
        for (int size : sizes) {
            double time_taken = run_experiment(tc, size);
            
            std::cout << std::left << std::fixed << std::setprecision(7);
            std::string time_str = std::to_string(time_taken);
            time_str = time_str.substr(0, time_str.find('.') + 8) + "s"; 
            
            std::cout << std::setw(15) << time_str;
        }
        std::cout << "\n";
    }

    return 0;
}