// Server TCP v2
// socket() -> bind() -> listen() -> ciclo infinito: accept() -> write() -> read() -> close()
// Compilazione: g++ serverTCPv2.cpp -o serverTCPv2
// Test (da un altro terminale): nc 127.0.0.1 5000

#include <iostream>
#include <cstring>      // memset, strlen
#include <cstdlib>      // EXIT_FAILURE
#include <unistd.h>     // close, read, write
#include <arpa/inet.h>  // sockaddr_in, htons, htonl, inet_ntoa
#include <sys/socket.h> // socket, bind, listen, accept

using namespace std;

#define PORTA 5000
#define CODA 5          // numero massimo di client in coda
#define DIM_BUFFER 1024

int main()
{
    // 1) socket(): creo il socket TCP
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0)
    {
        cerr << "Errore nella creazione del socket" << endl;
        return EXIT_FAILURE;
    }
    cout << "Socket creato" << endl;

    // 2) bind(): associo il socket a indirizzo e porta
    struct sockaddr_in indirizzoServer;
    memset(&indirizzoServer, 0, sizeof(indirizzoServer));
    indirizzoServer.sin_family = AF_INET;
    indirizzoServer.sin_addr.s_addr = htonl(INADDR_ANY); // tutte le interfacce
    indirizzoServer.sin_port = htons(PORTA);

    if (bind(serverSocket, (struct sockaddr *)&indirizzoServer, sizeof(indirizzoServer)) < 0)
    {
        cerr << "Errore nella bind" << endl;
        close(serverSocket);
        return EXIT_FAILURE;
    }
    cout << "Bind eseguita sulla porta " << PORTA << endl;

    // 3) listen(): metto il server in ascolto
    if (listen(serverSocket, CODA) < 0)
    {
        cerr << "Errore nella listen" << endl;
        close(serverSocket);
        return EXIT_FAILURE;
    }
    cout << "Server in ascolto..." << endl;

    // 4) ciclo infinito: servo un client alla volta
    while (true)
    {
        struct sockaddr_in indirizzoClient;
        socklen_t lunghezzaClient = sizeof(indirizzoClient);

        // accept(): aspetto e accetto il prossimo client in coda
        int clientSocket = accept(serverSocket, (struct sockaddr *)&indirizzoClient, &lunghezzaClient);
        if (clientSocket < 0)
        {
            cerr << "Errore nella accept" << endl;
            continue; // provo con il prossimo client
        }
        cout << "\nClient connesso: " << inet_ntoa(indirizzoClient.sin_addr)
             << ":" << ntohs(indirizzoClient.sin_port) << endl;

        // write(): invio il messaggio di benvenuto
        const char *benvenuto = "Benvenuto nel server TCP! Scrivi un messaggio:\n";
        if (write(clientSocket, benvenuto, strlen(benvenuto)) < 0)
        {
            cerr << "Errore nella write" << endl;
            close(clientSocket);
            continue;
        }

        // read(): leggo la risposta del client e la stampo
        char buffer[DIM_BUFFER];
        memset(buffer, 0, sizeof(buffer));
        int letti = read(clientSocket, buffer, sizeof(buffer) - 1);
        if (letti < 0)
            cerr << "Errore nella read" << endl;
        else if (letti == 0)
            cout << "Il client ha chiuso la connessione senza scrivere" << endl;
        else
            cout << "Messaggio del client: " << buffer << endl;

        // close(): chiudo la connessione con questo client e passo al prossimo
        close(clientSocket);
        cout << "Connessione chiusa" << endl;
    }

    // non si arriva mai qui (ciclo infinito), ma per completezza:
    close(serverSocket);
    return 0;
}
