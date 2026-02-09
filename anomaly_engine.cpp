#define GREEN  "\033[32m"
#define RED    "\033[31m"
#define YELLOW "\033[33m"
#define RESET  "\033[0m"

#include <iostream>
#include <fstream>
#include <ctime>

int main() {
    time_t now = time(0);
    tm* localTime = localtime(&now);

    int hour = localTime->tm_hour;

    if (hour < 6 || hour > 23) {
        std::ofstream log("logs/alerts.log", std::ios::app);
        log << "[ALERT] Unusual login time detected: " << hour << "\n";
        log.close();

        std::cout << YELLOW << "[ALERT] Unusual login time detected: " << hour << RESET << "\n";
    }

    return 0;
}

