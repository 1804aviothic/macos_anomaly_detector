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
    std::cout << "[*] Process monitoring started...\n";

    FILE* pipe = popen("ps aux", "r");
    if (!pipe) {
        std::cerr << "Failed to list processes\n";
        return 1;
    }

    char buffer[4096];
    while (fgets(buffer, sizeof(buffer), pipe)) {
        std::string line(buffer);

        if (line.find("/tmp") != std::string::npos ||
            line.find("/private") != std::string::npos ||
            line.find("/var") != std::string::npos) {

            time_t now = time(0);
            std::string timestamp = ctime(&now);
            timestamp.pop_back();

            std::ofstream log("logs/alerts.log", std::ios::app);
            log << "[SUSPICIOUS PROCESS] " << timestamp << " | " << line;
            log.close();

            std::cout << RED << "[SUSPICIOUS PROCESS] " <<RESET << line;
        }
    }

    pclose(pipe);
    return 0;
}

