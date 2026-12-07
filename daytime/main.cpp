#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

using namespace std;

int main()
{
    // IP-адрес и порт сервера Daytime
    const char* serverIP = "172.16.40.1";
    const int port = 13;

    // Создание UDP-сокета
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        cerr << "Ошибка создания сокета" << endl;
        return 1;
    }

    // Установка времени ожидания ответа (5 секунд)
    timeval timeout{};
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
                   &timeout, sizeof(timeout)) < 0)
    {
        cerr << "Ошибка установки тайм-аута" << endl;
        close(sock);
        return 1;
    }

    // Структура для хранения адреса сервера
    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    // Преобразование IP-адреса
    if (inet_pton(AF_INET, serverIP, &server.sin_addr) <= 0)
    {
        cerr << "Ошибка преобразования IP-адреса" << endl;
        close(sock);
        return 1;
    }

    // Отправка запроса серверу
    if (sendto(sock, "", 0, 0,
               (sockaddr*)&server, sizeof(server)) < 0)
    {
        cerr << "Ошибка отправки запроса" << endl;
        close(sock);
        return 1;
    }

    cout << "Запрос отправлен серверу Daytime..." << endl;

    // Буфер для получения ответа
    char buffer[1024];

    // Получение ответа от сервера
    ssize_t bytes = recvfrom(sock, buffer,
                             sizeof(buffer) - 1, 0,
                             nullptr, nullptr);

    if (bytes < 0)
    {
        cerr << "Сервер не ответил за 5 секунд."
             << endl;
        close(sock);
        return 1;
    }

    // Завершение полученной строки
    buffer[bytes] = '\0';

    cout << "Ответ сервера Daytime:" << endl;
    cout << buffer << endl;

    // Закрытие сокета
    close(sock);

    return 0;
}

