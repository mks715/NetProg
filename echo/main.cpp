#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

int main()
{
    const char* serverIP = "172.16.40.1";
	const int port = 7;

    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        cerr << "Ошибка создания сокета" << endl;
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    inet_pton(AF_INET, serverIP, &serverAddr.sin_addr);

    if (connect(sock, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) < 0)
    {
        cerr << "Ошибка подключения к серверу" << endl;
        close(sock);
        return 1;
    }

    string message;

    cout << "Введите сообщение: ";
    getline(cin, message);

    send(sock, message.c_str(), message.size(), 0);

    char buffer[1024] = {};

    int bytesReceived = recv(sock, buffer,
                             sizeof(buffer) - 1, 0);

    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0';
        cout << "Ответ сервера: " << buffer << endl;
    }

    close(sock);

    return 0;
}