#include <sys/socket.h>
#include <iostream>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <errno.h>
#include <stdlib.h>
using namespace std;
#define SERVER_ADDR "0.0.0.0"
#define SERVER_PORT 12345

int main()
{
    int s;
    struct sockaddr_in server_addr;

    // socket()
    s=socket(AF_INET, SOCK_STREAM, 0);
    if(s==-1)
    {
        cerr<<"Errore socket: "<<strerror(errno)<<endl;
        exit(EXIT_FAILURE);
    }
    cout<<"Socket creato"<<endl;

    // bind()
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(SERVER_PORT);
    server_addr.sin_addr.s_addr=inet_addr(SERVER_ADDR);
    if(bind(s, (struct sockaddr*) &server_addr, sizeof(server_addr))==-1)
    {
        cerr<<"Errore bind: "<<strerror(errno)<<endl;
        close(s);
        exit(EXIT_FAILURE);
    }
    cout<<"Bind sulla porta "<<SERVER_PORT<<endl;

    // listen()
    if(listen(s, 5)==-1)
    {
        cerr<<"Errore listen: "<<strerror(errno)<<endl;
        close(s);
        exit(EXIT_FAILURE);
    }
    cout<<"Server in ascolto..."<<endl;

    // ciclo infinito: un client alla volta
    while(true)
    {
        int c=accept(s, NULL, NULL);            // accetto il client
        cout<<"Client connesso"<<endl;

        write(c, "Benvenuto!\n", 11);           // scrivo il benvenuto

        char buffer[1024]={0};
        read(c, buffer, sizeof(buffer)-1);      // leggo la risposta
        cout<<"Il client dice: "<<buffer<<endl; // la stampo

        close(c);                               // chiudo e passo al prossimo
    }

    close(s);
    return 0;
}
