#define GREEN  "\033[32m"
#define RED    "\033[31m"
#define YELLOW "\033[33m"
#define RESET  "\033[0m"

#include <iostream>
#include <cstdio>
#include <string>
#include <fstream>
#include <ctime>

int main() {
    std::cout << "[*] Login monitoring started...\n";

    FILE* pipe = popen(
        "sudo log stream --predicate 'eventMessage CONTAINS \"login\"' --info",
        "r"
    );

    if (!pipe) {
        std::cerr << "Failed to open log stream\n";
        return 1;
    }

    char buffer[4096];
    while (fgets(buffer, sizeof(buffer), pipe)) {
        std::string line(buffer);

        if (line.find("loginwindow") != std::string::npos) {
            time_t now = time(0);
            std::string timestamp = ctime(&now);
            timestamp.pop_back();

            std::ofstream log("logs/alerts.log", std::ios::app);
            log << "[LOGIN EVENT] " << timestamp << " | " << line;
            log.close();

            std::cout << GREEN << "[LOGIN EVENT] "<< RESET << line;
        }
    }

    pclose(pipe);
    return 0;
}

