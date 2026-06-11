#include <iostream>
#include <thread>
#include <chrono>
#include <windows.h>

int client_count = 0;              
bool flag = false;  

void client_function(int max_clients) {
    for (int i = 0; i < max_clients; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        client_count++;
        std::cout << "[Клиент] Пришел новый клиент. В очереди: " << client_count << "\n";
    }
    
    flag = true;
    std::cout << "[Клиент] Все " << max_clients << " клиентов зашли в отделение.\n";
}

// Поток операциониста
void operator_function() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        if (client_count > 0) {
            client_count--;
            std::cout << "[Операционист] Обслужил клиента. В очереди: " << client_count << "\n";
        } else {
            std::cout << "[Операционист] Очередь пуста, ждет...\n";
        }
        
        if (flag && client_count == 0) {
            std::cout << "[Операционист] Все клиенты обслужены. Конец рабочего дня.\n";
            break;
        }
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int max_clients = 5; 
    
    std::cout << "Начало симуляции. Всего ожидается клиентов: " << max_clients << "\n\n";
    
    std::thread t1(client_function, max_clients);
    std::thread t2(operator_function);
    
    t1.join();
    t2.join();
    
    std::cout << "\nСимуляция завершена.\n";
    
    return 0;
}