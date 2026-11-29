/* operazioni_client.c
 *
 */

#include "multiget.h"
#include <rpc/rpc.h>
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <errno.h>
#define FILE_NAME_SIZE 256
#define COMANDO "scan_client server_host port, port [1024-65535] \n"
#define STORAGE "./Direttorio_Cliente"


int main(int argc, char *argv[]) {
    
    // controllo argomenti variabili
    char    *server;
    int     port,nread;
    
    {// controllo argomenti implementazione
        if (argc != 3) {
            fprintf(stderr, COMANDO);
            exit(1);
        }
        server = argv[1];
        port = atoi(argv[2]);

        nread = 0;
        while (argv[2][nread] != '\0')
        {
            if ((argv[2][nread] < '0') || (argv[2][nread] > '9'))
            {
                printf("Secondo argomento non intero\n");
                exit(2);
            }
            nread++;
        }
        port = atoi(argv[2]);
        if (port < 1024 || port > 65535)
        {
            printf("Porta scorretta...");
            exit(2);
        }
    }
    int fd_storage;
    DIR *dir_storage = opendir(STORAGE);
    if (dir_storage == NULL && errno == ENOENT) {
        // 0755 = rwxr-xr-x
        if (mkdir(STORAGE, 0755) < 0 && errno != EEXIST) {
            perror("Errore mkdir");
            return -1;
        }
        dir_storage = opendir(STORAGE);
    }
    if (dir_storage == NULL) {
        perror("Errore opendir");
        return -1;
    }
    fd_storage = dirfd(dir_storage);

    //creazione client RPC
    CLIENT  *cl;
    if ((cl = clnt_create(server, MULTIGETPROG, MULTIGETVERS, "udp")) == NULL) { // controllo errori 
        clnt_pcreateerror(server);
        exit(1);
    }


    struct sockaddr_in cliaddr, socket_passivo_addr;
       
    {/* INIZIALIZZAZIONE INDIRIZZO SERVER_SOCKET Client----------------------------------------- */
        memset((char *)&socket_passivo_addr, 0, sizeof(socket_passivo_addr));
        socket_passivo_addr.sin_family = AF_INET;
        socket_passivo_addr.sin_addr.s_addr = INADDR_ANY;
        socket_passivo_addr.sin_port = htons(port);
    }
    int listen_sd;
    const int on = 1;
    {/* CREAZIONE E SETTAGGI SOCKET D'ASCOLTO --------------------------------------- */
        listen_sd = socket(AF_INET, SOCK_STREAM, 0);
        if (listen_sd < 0)
        {
            perror("creazione socket ");
            exit(1);
        }
        printf("Client: creata la socket d'ascolto per la modalità passiva, listen_sd(fd)=%d\n",
               listen_sd);

        if (setsockopt(listen_sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0)
        {
            perror("set opzioni socket d'ascolto");
            exit(1);
        }
        printf("Client: set opzioni socket d'ascolto ok\n");

        if (bind(listen_sd, (struct sockaddr *)&socket_passivo_addr, sizeof(socket_passivo_addr)) < 0)
        {
            perror("bind socket d'ascolto");
            exit(1);
        }
        printf("Client: bind socket d'ascolto ok\n");

        if (listen(listen_sd, 5) < 0) // creazione coda d'ascolto
        {
            perror("listen");
            exit(1);
        }
        printf("Client: listen ok\n");
    }
    

    // implementazione filtro client
    nread=1;
    size_t lung;
    
    Argomenti_MultiGet_Client_Attivo arg_attivo;
    Risultato_MultiGet_Client_Attivo *ris_client_attivo;
    Argomenti_MultiGet_Client_Passivo arg_passivo;
    Risultato_MultiGet_Client_Passivo *ris_client_passivo;
    
    char    s[2];
    char nome_dir[FILE_NAME_SIZE];
    int soglia;
    char hostname[MAXLEN_NOME];

    fprintf(stdout,"Modalità servizio (A = attivo, P = passivo):\n");
    while(nread && scanf("%1s",s)==1){
        switch (s[0]){
            case 'A':
                fprintf(stdout,"Nome dir(EOF = end):\n");
                if((nread = scanf("%255s",nome_dir))==EOF)
                    break;

                { // inizializzazione argomento attivo
                    lung = strnlen(nome_dir,FILE_NAME_SIZE);
                    arg_attivo.n_dir.Nome_File_val          = (char *)malloc(lung+1);
                    if (arg_attivo.n_dir.Nome_File_val == NULL) {
                        fprintf(stderr, "Errore allocazione memoria per nome directory\n");
                        exit(1);
                    }
                    arg_attivo.n_dir.Nome_File_val[lung]    = '\0';
                     memcpy(arg_attivo.n_dir.Nome_File_val,nome_dir,lung);

                    printf("Controllo: %s\n",arg_attivo.n_dir.Nome_File_val);

                    arg_attivo.n_dir.Nome_File_len = strnlen(nome_dir,FILE_NAME_SIZE);
                }
                
                ris_client_attivo    = multigetclientattivo_1(&arg_attivo,cl);
                
                { // stampa risultato
                    printf("Risultato scan:\n");
                    printf("Nome dir:  %s\n",arg_attivo.n_dir.Nome_File_val);
                    printf("Codice: %d\n",ris_client_attivo->numero_file);
                    if(ris_client_attivo->numero_file==-1){
                        printf("Messaggio di errore: %s\n",ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.msg);
                    }else{
                        printf("Risultato multi-get attivo: \n");
                        printf("End-Point: %s:%d\n",
                            ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.ris.end_point.n_host.Nome_Host_val,
                            ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.ris.end_point.porta);
                        printf("Lista file [Nome_file]:\n");
                        for(int i=0;i<ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.ris.file_dir.Lista_File_len;i++){
                            Nome_File file = ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.ris.file_dir.Lista_File_val[i];
                            printf("[%.*s],",(int)file.Nome_File_len,file.Nome_File_val);
                        }
                        printf("\n");
                    }
                }
                struct hostent *host;
                struct sockaddr_in clientaddr, servaddr;
                int sd;
        
                {
                    memset((char *)&servaddr, 0, sizeof(struct sockaddr_in));
                    servaddr.sin_family = AF_INET;
                    host = gethostbyname(
                        ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.ris.end_point.n_host.Nome_Host_val);
                    servaddr.sin_addr.s_addr = ((struct in_addr *)(host->h_addr))->s_addr;
                    servaddr.sin_port = htons(ris_client_attivo->Risultato_MultiGet_Client_Attivo_u.ris.end_point.porta);
                }   
    
                {/* CREAZIONE SOCKET ------------------------------------ */
                    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
                    {
                        perror("Client: errore apertura socket");
                        continue;
                    }
                }
                {/* Operazione di BIND implicita nella connect */
                    if (connect(sd, (struct sockaddr *)&servaddr, sizeof(struct sockaddr_in)) < 0)
                    {
                        perror("Client: errore connect");
                        continue;
                    }
                    printf("Client connect ok\n");
                }
                {//trasmissione dir
                    int termino = 0,nwrite,nread;
                    DIR *dir;
                    struct dirent *dd;
                    struct stat path_stat;
                    char fileName[LEN_MSG];
                    int fd;
                    char c;
                    off_t fileSize;
                    while (termino != 1)
                    {
                        int size = 0;
                        if ((nwrite = write(sd, nome_dir, LEN_MSG)) < 0)
                        {  
                            perror("Client: errore scrittura nome direttorio");
                            continue;
                        }
                        printf("Client: Nome direttorio: %s\n", nome_dir);
                        if ((nread = read(sd, &size, sizeof(int))) < 0)
                        {
                            perror("Client: errore lettura dimensione direttorio");
                            continue;
                        }
                        printf("Client: Numero file: %i \n", size);
                        for(int i=0;i<size;i++){ //trasferimento direttorio
                            if ((nread = read(sd, fileName, LEN_MSG)) < 0)
                            {
                                perror("Client: errore lettura nome file");
                                continue;
                            }
                            printf("Client: Nome file: %s\n", fileName);
                            if ((fd = openat(fd_storage, fileName, O_RDWR | O_CREAT | O_TRUNC, 0644)) < 0) {
                                perror("Errore openat");
                                termino = 1;
                                break;
                            }
                            if ((nread = read(sd, &fileSize, sizeof(off_t))) < 0)
                            {
                                perror("Client: errore lettura dimensione file");
                                continue;
                            }
                            printf("Client: Dimensione file: %lo\n", fileSize);
                            printf("Client: Inizio trasferimento file %d: %s\n",(i+1), fileName);
                            for(off_t j=0;j<fileSize;j++){
                                nread = read(sd, &c,sizeof(char));
                                nwrite = write(fd,&c,sizeof(char));
                                if(nread<0 || nwrite<0){
                                    perror("Client: errore trasferimento file");
                                    termino=1;
                                    break;
                                }
                            }
                            printf("Client: Fine trasferimento file\n");
                            close(fd);
                        }
                        termino = 1;
                    }
                    closedir(dir);
                    printf("Client: Terminato\n");
                    close(sd);
                }
                break;
            case 'P':
                fprintf(stdout,"Nome dir(EOF = end):\n");
                if((nread = scanf("%255s",nome_dir))==EOF)
                    break;

                { // inizializzazione argomento passivo
                    lung = strnlen(nome_dir,FILE_NAME_SIZE);
                    arg_passivo.n_dir.Nome_File_val          = (char *)malloc(lung+1);
                    if (arg_passivo.n_dir.Nome_File_val == NULL) {
                        fprintf(stderr, "Errore allocazione memoria per nome directory\n");
                        exit(1);
                    }
                    arg_passivo.n_dir.Nome_File_val[lung]    = '\0';
                    memcpy(arg_passivo.n_dir.Nome_File_val,nome_dir,lung);

                    printf("Controllo: %s\n",arg_passivo.n_dir.Nome_File_val);

                    arg_passivo.n_dir.Nome_File_len = strnlen(nome_dir,FILE_NAME_SIZE);

                    if (gethostname(hostname, sizeof(hostname)) < 0) {
                        perror("gethostname");
                        exit(1);
                    }
                    arg_passivo.end_point.n_host.Nome_Host_val = strdup(hostname);
                    arg_passivo.end_point.n_host.Nome_Host_len =
                        strlen(arg_passivo.end_point.n_host.Nome_Host_val);
                    arg_passivo.end_point.porta = port;
                }
                
                ris_client_passivo    = multigetclientpassivo_1(&arg_passivo,cl);
                
                { // stampa risultato
                    printf("Risultato scan:\n");
                    printf("Nome dir:  %s\n",arg_passivo.n_dir.Nome_File_val);
                    printf("Codice: %d\n",ris_client_passivo->numero_file);
                    if(ris_client_passivo->numero_file==-1){
                        printf("Messaggio di errore: %s\n",ris_client_passivo->Risultato_MultiGet_Client_Passivo_u.msg);
                    }else{
                        printf("Risultato multi-get passivo: \n");
                        printf("Lista file [Nome_file]:\n");
                        for(int i=0;i<ris_client_passivo->Risultato_MultiGet_Client_Passivo_u.file_dir.Lista_File_len;i++){
                            Nome_File file = ris_client_passivo->Risultato_MultiGet_Client_Passivo_u.file_dir.Lista_File_val[i];
                            printf("[%.*s],",(int)file.Nome_File_len,file.Nome_File_val);
                        }
                        printf("\n");
                    }
                }
                int conn_sd;
                //aspetto connessione passiva
                if ((conn_sd = accept(listen_sd, NULL, NULL)) < 0){
                    perror("accept");
                    exit(1);
                }
                printf("Client: accettata richiesta di connessione passiva, conn_sd=%d\n", conn_sd);
                {//trasmissione dir
                    int termino = 0,nwrite,nread;
                    DIR *dir;
                    struct dirent *dd;
                    struct stat path_stat;
                    char fileName[LEN_MSG];
                    int fd;
                    char c;
                    off_t fileSize;
                    while (termino != 1)
                    {
                        int size = 0;
                        if ((nwrite = write(conn_sd, nome_dir, LEN_MSG)) < 0)
                        {  
                            perror("Client: errore scrittura nome direttorio");
                            continue;
                        }
                        printf("Client: Nome direttorio: %s\n", nome_dir);
                        if ((nread = read(conn_sd, &size, sizeof(int))) < 0)
                        {
                            perror("Client: errore lettura dimensione direttorio");
                            continue;
                        }
                        printf("Client: Numero file: %i \n", size);
                        for(int i=0;i<size;i++){ //trasferimento direttorio
                            if ((nread = read(conn_sd, fileName, LEN_MSG)) < 0)
                            {
                                perror("Client: errore lettura nome file");
                                continue;
                            }
                            printf("Client: Nome file: %s\n", fileName);
                            if ((fd = openat(fd_storage, fileName, O_RDWR | O_CREAT | O_TRUNC, 0644)) < 0) {
                                perror("Errore openat");
                                termino = 1;
                                continue;
                            }
                            if ((nread = read(conn_sd, &fileSize, sizeof(off_t))) < 0)
                            {
                                perror("Client: errore lettura dimensione file");
                                continue;
                            }
                            printf("Client: Dimensione file: %lo\n", fileSize);
                            printf("Client: Inizio trasferimento file %d: %s\n",(i+1), fileName);
                            for(off_t j=0;j<fileSize;j++){
                                nread = read(conn_sd, &c,sizeof(char));
                                nwrite = write(fd,&c,sizeof(char));
                                if(nread<0 || nwrite<0){
                                    perror("Client: errore trasferimento file");
                                    exit(1);
                                }
                            }
                            printf("Client: Fine trasferimento file\n");
                            close(fd);
                        }
                        termino = 1;
                    }
                    closedir(dir);
                    printf("Client: Terminato\n");
                    close(conn_sd);
                }
                
                break;
            default:
            
                fprintf(stdout,"Modalità servizio (A = attivo, P = passivo):\n");
                continue;
        }
        fprintf(stdout,"Modalità servizio (A = attivo, P = passivo):\n");
    }
    //exit
    clnt_destroy(cl);
}
