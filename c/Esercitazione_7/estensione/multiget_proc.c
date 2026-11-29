/* operazioni_proc.c
 * 	+implementazione delle procedure remote: "somma" e "moltiplicazione".
 *	+include operazioni.h.
 */

#include "multiget.h"
#include <rpc/rpc.h>
#include <stdio.h>
#include <fcntl.h>
#include <dirent.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#define BUFFER_SIZE 256
#define MAX_SIZE_LISTA 8
#define LOG_FILE "multiget_server.log"

extern Endpoint server_end_point;
extern pid_t pid_server;

static void log_message(const char *format, ...) {
    FILE *log = fopen(LOG_FILE, "a");
    if (log == NULL) {
        fprintf(stderr, "Errore apertura log %s\n", LOG_FILE);
        return;
    }

    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", local_time);
    fprintf(log, "[%s] ", timestamp);

    va_list args;
    va_start(args, format);
    vfprintf(log, format, args);
    va_end(args);
    fflush(log);
    fclose(log);
}

Risultato_MultiGet_Client_Attivo * multigetclientattivo_1_svc(Argomenti_MultiGet_Client_Attivo *arg, struct svc_req *rp) {
    
    static Risultato_MultiGet_Client_Attivo ris;
    xdr_free((xdrproc_t)xdr_Risultato_MultiGet_Client_Attivo, (char *)&ris);

    int     fd;
    char *  nome_dir= arg->n_dir.Nome_File_val;
    
    if (nome_dir == NULL) {
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Attivo_u.msg, "Nome directory NULL",20);
        ris.Risultato_MultiGet_Client_Attivo_u.msg[20] = '\0';
        return (&ris);
    }

    log_message("Nome directory ricevuto: %s\n", nome_dir);

    DIR *dir;
    if((dir=opendir(nome_dir))<0){
        log_message("Errore opendir: %s\n", nome_dir);
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Attivo_u.msg, "Errore opendir",15);
        ris.Risultato_MultiGet_Client_Attivo_u.msg[15] = '\0';
        return (&ris);
    }
    log_message("Directory si apre: %s\n", nome_dir);

    struct dirent *dd;
    struct stat path_stat;
    size_t l_nome;
    int size_lista = 10;
    int current_size = 0;

    ris.Risultato_MultiGet_Client_Attivo_u.ris.file_dir.Lista_File_val = malloc(sizeof(Nome_File) * size_lista);
    Nome_File* lf = ris.Risultato_MultiGet_Client_Attivo_u.ris.file_dir.Lista_File_val;
    if (ris.Risultato_MultiGet_Client_Attivo_u.ris.file_dir.Lista_File_val == NULL) {
        closedir(dir);
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Attivo_u.msg, "Errore allocazione server",25);
        ris.Risultato_MultiGet_Client_Attivo_u.msg[25] = '\0';
        return (&ris);
    }

    while ((dd = readdir(dir)) != NULL){
        if (dd->d_type == DT_REG){
            if ((fd = openat(dirfd(dir), dd->d_name, O_RDONLY)) < 0){
                log_message("Non riesco ad aprire file %s, procedo\n", dd->d_name);
                continue;
            }
            fstat(fd, &path_stat);
            
            if (current_size >= size_lista) {
                size_lista = size_lista + 10;
                lf = realloc(lf, sizeof(Nome_File) * size_lista);
                if (lf == NULL) {
                    closedir(dir);
                    ris.numero_file = -1;
                    strncpy(ris.Risultato_MultiGet_Client_Attivo_u.msg, "Errore riallocazione server",28);
                    ris.Risultato_MultiGet_Client_Attivo_u.msg[28] = '\0';
                    return (&ris);
                }
            }
            
            l_nome = strlen(dd->d_name);
            lf[current_size].Nome_File_val = malloc(l_nome + 1);
            strcpy(lf[current_size].Nome_File_val,dd->d_name);
            lf[current_size].Nome_File_len=l_nome;
            log_message("Inserisco lista file: %s lung %ld\n",
            lf[current_size].Nome_File_val, (long)path_stat.st_size);
            current_size++;
        }
        close(fd);
    }
    closedir(dir);
    ris.Risultato_MultiGet_Client_Attivo_u.ris.file_dir.Lista_File_len = current_size;
    ris.numero_file = current_size;
    log_message("Directory scan completato: %d file\n", current_size);
    for (int i = 0; i < current_size; i++) 
        log_message("File %d: %s\n", i, lf[i].Nome_File_val);
    
    ris.Risultato_MultiGet_Client_Attivo_u.ris.end_point=server_end_point;
    return (&ris);
}

Risultato_MultiGet_Client_Passivo * multigetclientpassivo_1_svc(Argomenti_MultiGet_Client_Passivo *arg, struct svc_req *rp) {
    
    static Risultato_MultiGet_Client_Passivo ris;
    xdr_free((xdrproc_t)xdr_Risultato_MultiGet_Client_Passivo, (char *)&ris);

    int     fd;
    char *  nome_dir= arg->n_dir.Nome_File_val;
    
    if (nome_dir == NULL) {
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Passivo_u.msg, "Nome directory NULL",20);
        ris.Risultato_MultiGet_Client_Passivo_u.msg[20] = '\0';
        return (&ris);
    }

    log_message("Nome directory ricevuto: %s\n", nome_dir);
    

    DIR *dir;
    if((dir=opendir(nome_dir))<0){
        log_message("Errore opendir: %s\n", nome_dir);
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Passivo_u.msg, "Errore opendir",15);
        ris.Risultato_MultiGet_Client_Passivo_u.msg[15] = '\0';
        return (&ris);
    }
    log_message("Directory si apre: %s\n", nome_dir);

    struct dirent *dd;
    struct stat path_stat;
    size_t l_nome;
    int size_lista = 10;
    int current_size = 0;

    ris.Risultato_MultiGet_Client_Passivo_u.file_dir.Lista_File_val = malloc(sizeof(Nome_File) * size_lista);
    Nome_File* lf = ris.Risultato_MultiGet_Client_Passivo_u.file_dir.Lista_File_val;
    if (ris.Risultato_MultiGet_Client_Passivo_u.file_dir.Lista_File_val == NULL) {
        closedir(dir);
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Passivo_u.msg, "Errore allocazione server",25);
        ris.Risultato_MultiGet_Client_Passivo_u.msg[25] = '\0';
        return (&ris);
    }

    while ((dd = readdir(dir)) != NULL){
        if (dd->d_type == DT_REG){
            if ((fd = openat(dirfd(dir), dd->d_name, O_RDONLY)) < 0){
                log_message("Non riesco ad aprire file %s, procedo\n", dd->d_name);
                continue;
            }
            fstat(fd, &path_stat);
            
            if (current_size >= size_lista) {
                size_lista = size_lista + 10;
                lf = realloc(lf, sizeof(Nome_File) * size_lista);
                if (lf == NULL) {
                    closedir(dir);
                    ris.numero_file = -1;
                    strncpy(ris.Risultato_MultiGet_Client_Passivo_u.msg, "Errore riallocazione server",28);
                    ris.Risultato_MultiGet_Client_Passivo_u.msg[28] = '\0';
                    return (&ris);
                }
            }
            
            l_nome = strlen(dd->d_name);
            lf[current_size].Nome_File_val = malloc(l_nome + 1);
            strcpy(lf[current_size].Nome_File_val,dd->d_name);
            lf[current_size].Nome_File_len=l_nome;
            log_message("Inserisco lista file: %s lung %ld\n",
            lf[current_size].Nome_File_val, (long)path_stat.st_size);
            current_size++;
        }
        close(fd);
    }
    closedir(dir);
    ris.Risultato_MultiGet_Client_Passivo_u.file_dir.Lista_File_len = current_size;
    ris.numero_file = current_size;
    log_message("Directory scan completato: %d file\n", current_size);
    for (int i = 0; i < current_size; i++) 
        log_message("File %d: %s\n", i, lf[i].Nome_File_val);
    int pid;
    if((pid=fork())==0){ // figlio
        log_message("Avvio server passivo: %d\n",pid);

        struct hostent *host;
        struct sockaddr_in clientaddr, servaddr;
        socklen_t len;
        int num1,sd;
        
        {
            memset((char *)&servaddr, 0, sizeof(struct sockaddr_in));
            servaddr.sin_family = AF_INET;
            host = gethostbyname(arg->end_point.n_host.Nome_Host_val);
            servaddr.sin_addr.s_addr = ((struct in_addr *)(host->h_addr))->s_addr;
            servaddr.sin_port = htons(arg->end_point.porta);
        }
    
        {/* CREAZIONE SOCKET ------------------------------------ */
            if ((sd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
            {
                log_message("Server %d: errore apertura socket", pid);
                exit(1);
            }
            log_message("Server %d: creata la socket sd=%d\n", pid, sd);
        }
        {/* Operazione di BIND implicita nella connect */
            if (connect(sd, (struct sockaddr *)&servaddr, sizeof(struct sockaddr_in)) < 0)
            {
                log_message("Server %d: errore connect", pid);
                exit(1);
            }
            log_message("Server %d: connect ok\n",pid);
        }
        
             {//trasmissione dir
                    int termino = 0,nwrite,nread;
                    DIR *dir;
                    struct dirent *dd;
                    struct stat path_stat;
                    char nome_dir[MAXLEN_NOME];
                    char buffer[MAXLEN_NOME];
                    int fd;
                    off_t fileSize;
                    while (termino != 1)
                    {
                        int size = 0;
                        if ((nread = read(sd, nome_dir, LEN_MSG)) < 0)
                        {
                            termino = 1;
                            continue;
                        }
                        printf("Nome direttorio: %s\n", nome_dir);
                        if ((dir = opendir(nome_dir)) == NULL)
                        {
                            perror("Apertura direttorio");
                            continue;
                        }
                        printf("Aperto direttorio %s\n", nome_dir);
                        while ((dd = readdir(dir)) != NULL)
                            if (dd->d_type == DT_REG)
                                size++;
                        rewinddir(dir);
                        if ((nwrite = write(sd, &size, sizeof(int))) < 0)
                        {
                            perror("Invio dimensione directorio");
                            continue;
                        }
                        printf("[OUT] Numero file: %i \n", size);
                        for(int i=0;i<size;i++){ //trasferimento direttorio
                            if ((dd = readdir(dir)) != NULL && dd->d_type == DT_REG)
                            {
                                if ((fd = openat(dirfd(dir), dd->d_name, O_RDONLY)) < 0)
                                {
                                    perror("Apertura file");
                                    continue;
                                }
                                fstat(fd, &path_stat);
                                fileSize = path_stat.st_size;
                                if ((nwrite = write(sd, dd->d_name, LEN_MSG)) < 0)
                                {
                                    perror("Invio nome file");
                                    continue;
                                }
                                printf("[OUT] Nome file: %s\n", dd->d_name);
                                if ((nwrite = write(sd, &fileSize, sizeof(off_t))) < 0)
                                {
                                    perror("Invio dimensione file");
                                    continue;
                                }
                                printf("[OUT] Dimensione file: %lo\n", fileSize);
                            
                                printf("[OUT] Inizio trasferimento file %d:%s\n",i, dd->d_name);
                                while((nread = read(fd, buffer, MAXLEN_NOME)) > 0){
                                    if ((nwrite = write(sd, buffer, nread)) < 0)
                                    {
                                        perror("Invio file");
                                        continue;
                                    }
                                }
                                printf("[OUT] Fine trasferimento file\n");
                                close(fd);
                            }
                        }
                        termino = 1;
                        closedir(dir);
                    }
                    printf("Termino\n");
                    close(sd);
                }
           
        log_message("Server passivo terminato: %d\n",pid);
        exit(0);
    }else if(pid<0){
        log_message("Errore fork server passivo\n");
        ris.numero_file = -1;
        strncpy(ris.Risultato_MultiGet_Client_Passivo_u.msg, "Errore fork server passivo",28);
        ris.Risultato_MultiGet_Client_Passivo_u.msg[28] = '\0';
        return (&ris);
    }
    return (&ris);
}