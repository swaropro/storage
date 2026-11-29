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
#define MAX_CODA 5
#define DIM_BUFFER 1024
int main()
{
    int s;
    int risBIND;
    int risLISTEN;
    struct sockaddr_in server_addr;

    // --- PARTE 1: socket(), bind(), listen() ---
    cout<<"Tentativo della creazione della socket"<<endl;
    s=socket(AF_INET, SOCK_STREAM, 0);
    if(s!=-1)
    {
        cout<<"Socket creato con successo"<<endl;
        cout<<"Il file descriptor del socket e': "<<s<<endl;
        server_addr.sin_family=AF_INET;
        server_addr.sin_port=htons(SERVER_PORT);
        server_addr.sin_addr.s_addr=inet_addr(SERVER_ADDR);
        risBIND=bind(s, (struct sockaddr*) &server_addr, sizeof(server_addr));
        if(risBIND!=-1)
        {
            cout<<"Bind effettuato con successo su indirizzo: "<<SERVER_ADDR<<" e numero di porta: "<<SERVER_PORT<<endl;
            risLISTEN=listen(s, MAX_CODA);
            if(risLISTEN!=-1)
            {
                cout<<"Server in ascolto..."<<endl;
            }
            else
            {
                cerr<<"Errore nella listen con codice errore: "<<errno<<endl;
                cerr<<"La descrizione dell'errore e': "<<strerror(errno)<<endl;
                close(s);
                exit(EXIT_FAILURE);
            }
        }
        else
        {
            cerr<<"Errore nella bind con codice errore: "<<errno<<endl;
            cerr<<"La descrizione dell'errore e': "<<strerror(errno)<<endl;
            close(s);
            exit(EXIT_FAILURE);
        }
    }
    else
    {
        cerr<<"Errore nella creazione del socket con codice errore: "<<errno<<endl;
        cerr<<"La descrizione dell'errore e': "<<strerror(errno)<<endl;
        exit(EXIT_FAILURE);
    }

    // --- PARTE 2 (v2): ciclo infinito con accept(), write(), read() ---
    int c;                              // socket del client connesso
    struct sockaddr_in client_addr;
    socklen_t client_len;
    char buffer[DIM_BUFFER];
    const char* benvenuto="Benvenuto nel server TCP! Scrivi un messaggio:\n";
    int risWRITE;
    int risREAD;

    while(true)
    {
        cout<<endl<<"In attesa di un client..."<<endl;
        client_len=sizeof(client_addr);
        c=accept(s, (struct sockaddr*) &client_addr, &client_len);
        if(c!=-1)
        {
            cout<<"Client connesso da: "<<inet_ntoa(client_addr.sin_addr)<<" porta: "<<ntohs(client_addr.sin_port)<<endl;

            // invio il messaggio di benvenuto
            risWRITE=write(c, benvenuto, strlen(benvenuto));
            if(risWRITE!=-1)
            {
                cout<<"Messaggio di benvenuto inviato"<<endl;

                // leggo la risposta del client
                memset(buffer, 0, DIM_BUFFER);
                risREAD=read(c, buffer, DIM_BUFFER-1);
                if(risREAD>0)
                {
                    cout<<"Messaggio ricevuto dal client: "<<buffer<<endl;
                }
                else if(risREAD==0)
                {
                    cout<<"Il client ha chiuso la connessione senza scrivere"<<endl;
                }
                else
                {
                    cerr<<"Errore nella read con codice errore: "<<errno<<endl;
                    cerr<<"La descrizione dell'errore e': "<<strerror(errno)<<endl;
                }
            }
            else
            {
                cerr<<"Errore nella write con codice errore: "<<errno<<endl;
                cerr<<"La descrizione dell'errore e': "<<strerror(errno)<<endl;
            }

            // chiudo la connessione con questo client e passo al prossimo
            close(c);
            cout<<"Connessione con il client chiusa"<<endl;
        }
        else
        {
            cerr<<"Errore nella accept con codice errore: "<<errno<<endl;
            cerr<<"La descrizione dell'errore e': "<<strerror(errno)<<endl;
        }
    }

    close(s);
    return 0;
}
