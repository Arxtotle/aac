// Compile (Windows MinGW): g++ -std=c++17 server.cpp -o converter.exe -lws2_32
// Run:                     ./converter.exe   (open http://localhost:8080)

#include <winsock2.h>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <iostream>

#pragma comment(lib, "ws2_32.lib")

std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

std::string getParam(const std::string& query, const std::string& key) {
    std::string target = key + "=";
    size_t start = query.find(target);
    if (start == std::string::npos) return "";
    start += target.size();
    size_t end = query.find_first_of(" &\r\n", start);
    return query.substr(start, end - start);
}

std::string convertTemp(double value, const std::string& mode) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2);
    if (mode == "f2c") {
        double c = (value - 32.0) * 5.0 / 9.0;
        out << value << " °F = " << c << " °C";
    } else {
        double f = (value * 9.0 / 5.0) + 32.0;
        out << value << " °C = " << f << " °F";
    }
    return out.str();
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverFd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(serverFd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    listen(serverFd, 10);

    std::cout << "Server running at http://localhost:8080\n";

    while (true) {
        SOCKET client = accept(serverFd, nullptr, nullptr);
        if (client == INVALID_SOCKET) continue;

        char buf[2048]{};
        int len = recv(client, buf, sizeof(buf) - 1, 0);
        if (len > 0) {
            std::string req(buf, len);
            std::string valStr = getParam(req, "val");
            std::string modeStr = getParam(req, "mode");

            std::string resultText = "Enter a number and click Convert.";
            if (!valStr.empty()) {
                try {
                    double num = std::stod(valStr);
                    resultText = convertTemp(num, modeStr);
                } catch (...) {
                    resultText = "Invalid number.";
                }
            }

            std::string html = readFile("webfront.html");
            size_t pos = html.find("{{RESULT}}");
            if (pos != std::string::npos) {
                html.replace(pos, 10, resultText);
            }

            std::string response =
                "HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html; charset=utf-8\r\n"
                "Content-Length: " + std::to_string(html.size()) + "\r\n"
                "Connection: close\r\n\r\n" + html;

            send(client, response.c_str(), static_cast<int>(response.size()), 0);
        }
        closesocket(client);
    }

    closesocket(serverFd);
    WSACleanup();
    return 0;
}