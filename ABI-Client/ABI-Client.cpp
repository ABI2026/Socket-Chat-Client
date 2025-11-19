#include "../Socket/Socket.hpp"
#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <windows.h>

using namespace std;
std::atomic<bool> listening(true);

constexpr int SERVER_PORT = 5060;
constexpr auto SERVER_IP = "10.35.69.98";

void listenToServer(Socket& client) {
    char antwort[512];
    while (listening) {
        int bytesReceived = client.read(antwort, 511);
        if (bytesReceived > 0) {
            antwort[bytesReceived] = '\0';
            std::cout << "\n< " << antwort << std::endl;
            std::cout << "> ";
            std::cout.flush();
        }
        else {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

int main() {
    bool running = true;
    while (running) {
        system("cls");
        system("color 4B");
        system("mode 80,25");

        std::cout << "=== TCP-Client ===" << endl;
        std::cout << "Verbinde mit Server " << SERVER_IP << ":" << SERVER_PORT << " ..." << endl;

        Socket client(SERVER_IP, SERVER_PORT);

        while (client.connect() == 0) {
            std::cout << ".";
            Sleep(400);
        }

        std::cout << endl << "Verbindung erfolgreich aufgebaut!" << endl;

        bool connected = true;
        running = true;
        listening = true;

        std::thread listenerThread(listenToServer, std::ref(client));

        while (running) {
            std::cout << "> ";
            string befehl = "";
            getline(cin, befehl);

            client.write(befehl);

            if (befehl == "quit") {
                running = false;
                listening = false;
            }
        }

        listenerThread.join();

        char input = ' ';
        std::cout << "Neuen Client erstellen? Y/N" << endl;
        std::cin >> input;
        std::cin.ignore();

        if (input == 'Y' || input == 'y') running = true;
        else running = false;

        connected = false;
    }

    std::cout << "Client wurde beendet." << endl;
    system("pause");
    return 0;
}
