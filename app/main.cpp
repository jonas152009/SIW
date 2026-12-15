#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string>
#include <ctime>
#include <fstream>
#include <sstream>
#include <iostream>

int main()
{

    std::stringstream buffer;
    int serverFD = socket(AF_INET, SOCK_STREAM, 0); // Index für die interne Nutzung der Socket-Datenstruktur worüber verbindung zwischen .

    sockaddr_in addr{}; // Dem Server wird die IP Adresse und ein Port zugeteilt.
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(serverFD, (sockaddr *)&addr, sizeof(addr)); // Hier wird gesagt "nimm die Adresse vom server und benutze ihn als Kommunikationsendpunkt."

    listen(serverFD, 10); // Socket fängt an Anfragen anzunehmen.

    std::ifstream home_file("app/html/home.html"); // lesen der .html

    buffer << home_file.rdbuf();

    while (true)
    {
        int clientFD = accept(serverFD, nullptr, nullptr);
        std::string body = buffer.str();
        std::string answer =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Content-Length: " +
            std::to_string(body.size()) + "\r\n"
                                          "Connection: close\r\n\r\n" +
            body;

        send(clientFD, answer.c_str(), answer.size(), 0);
        close(clientFD);
    }
}