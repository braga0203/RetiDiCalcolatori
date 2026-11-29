/*
 * Sostituisce File: multiget_svc.c
 */

#include "multiget.h"
#include <stdio.h>
#include <stdlib.h>
#include <rpc/pmap_clnt.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h> 
#include <errno.h>
#include <signal.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/select.h>

#define COMANDO "scan_client port, port [1024-65535] \n"
#ifndef SIG_PF
#define SIG_PF void(*)(int)
#endif

static pid_t pid_server;

static void
multigetprog_1(struct svc_req *rqstp, register SVCXPRT *transp)
{
	union {
		Argomenti_MultiGet_Client_Attivo multigetclientattivo_1_arg;
		Argomenti_MultiGet_Client_Passivo multigetclientpassivo_1_arg;
	} argument;
	char *result;
	xdrproc_t _xdr_argument, _xdr_result;
	char *(*local)(char *, struct svc_req *);

	switch (rqstp->rq_proc) {
	case NULLPROC:
		(void) svc_sendreply (transp, (xdrproc_t) xdr_void, (char *)NULL);
		return;

	case MULTIGETCLIENTATTIVO:
		_xdr_argument = (xdrproc_t) xdr_Argomenti_MultiGet_Client_Attivo;
		_xdr_result = (xdrproc_t) xdr_Risultato_MultiGet_Client_Attivo;
		local = (char *(*)(char *, struct svc_req *)) multigetclientattivo_1_svc;
		break;

	case MULTIGETCLIENTPASSIVO:
		_xdr_argument = (xdrproc_t) xdr_Argomenti_MultiGet_Client_Passivo;
		_xdr_result = (xdrproc_t) xdr_Risultato_MultiGet_Client_Passivo;
		local = (char *(*)(char *, struct svc_req *)) multigetclientpassivo_1_svc;
		break;

	default:
		svcerr_noproc (transp);
		return;
	}
	memset ((char *)&argument, 0, sizeof (argument));
	if (!svc_getargs (transp, (xdrproc_t) _xdr_argument, (caddr_t) &argument)) {
		svcerr_decode (transp);
		return;
	}
	result = (*local)((char *)&argument, rqstp);
	if (result != NULL && !svc_sendreply(transp, (xdrproc_t) _xdr_result, result)) {
		svcerr_systemerr (transp);
	}
	if (!svc_freeargs (transp, (xdrproc_t) _xdr_argument, (caddr_t) &argument)) {
		fprintf (stderr, "%s", "unable to free arguments");
		exit (1);
	}
	return;
}

void gestore_rpc(int signo)
{
    int stato;
    printf("\nEsecuzione gestore di SIGCHLD RPC\n");
    wait(&stato);
}
void gestore(int signo)
{
    int stato;
    printf("\nEsecuzione gestore di SIGCHLD\n");
    wait(&stato);
}


Endpoint server_end_point;
int
main (int argc, char **argv)
{
    
 
    pid_server = getpid();
    // variabili per il controllo degli argomenti
    int     nread;
    {// controllo argomenti implementazione
        if (argc != 2) {
            fprintf(stderr, COMANDO);
            exit(1);
        }
        server_end_point.porta = atoi(argv[1]);

        nread = 0;
        while (argv[1][nread] != '\0')
        {
            if ((argv[1][nread] < '0') || (argv[1][nread] > '9'))
            {
                printf("Secondo argomento non intero\n");
                exit(2);
            }
            nread++;
        }
        server_end_point.porta = atoi(argv[1]);
        if (server_end_point.porta < 1024 || server_end_point.porta > 65535)
        {
            printf("Porta scorretta...");
            exit(2);
        }
    }
   
    struct sockaddr_in cliaddr, socket_passivo_addr;
       
    {/* INIZIALIZZAZIONE INDIRIZZO SERVER_SOCKET Client----------------------------------------- */
        memset((char *)&socket_passivo_addr, 0, sizeof(socket_passivo_addr));
        socket_passivo_addr.sin_family = AF_INET;
        socket_passivo_addr.sin_addr.s_addr = INADDR_ANY;
        socket_passivo_addr.sin_port = htons(server_end_point.porta);
    }
    int listen_sd;
    char hostname[1024];
    const int on = 1;
    {/* CREAZIONE E SETTAGGI SOCKET D'ASCOLTO e definizione end_point---------------------------- */
        listen_sd = socket(AF_INET, SOCK_STREAM, 0);
        if (listen_sd < 0)
        {
            perror("creazione socket ");
            exit(1);
        }
        printf("Server: creata la socket d'ascolto per la modalità passiva, listen_sd(fd)=%d\n",
               listen_sd);

        if (setsockopt(listen_sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0)
        {
            perror("set opzioni socket d'ascolto");
            exit(1);
        }
        printf("Server: set opzioni socket d'ascolto ok\n");

        if (bind(listen_sd, (struct sockaddr *)&socket_passivo_addr, sizeof(socket_passivo_addr)) < 0)
        {
            perror("bind socket d'ascolto");
            exit(1);
        }
        printf("Server: bind socket d'ascolto ok\n");
        
        if (gethostname(hostname, sizeof(hostname)) < 0) {
            perror("gethostname");
            exit(1);
        }
        server_end_point.n_host.Nome_Host_val = strdup(hostname);
        server_end_point.n_host.Nome_Host_len = strlen(hostname);

        if (listen(listen_sd, 5) < 0) // creazione coda d'ascolto
        {
            perror("listen");
            exit(1);
        }
        printf("Server: listen ok\n");
    }
    
    int pid_rpc_demon;
    if ((pid_rpc_demon = fork()) == 0) {
        signal(SIGCHLD, gestore_rpc);
        register SVCXPRT *transp;
        pmap_unset (MULTIGETPROG, MULTIGETVERS);

	    transp = svcudp_create(RPC_ANYSOCK);
	    if (transp == NULL) {
		    fprintf (stderr, "%s", "cannot create udp service.");
		    exit(1);
	    }
	    if (!svc_register(transp, MULTIGETPROG, MULTIGETVERS, multigetprog_1, IPPROTO_UDP)) {
		    fprintf (stderr, "%s", "unable to register (MULTIGETPROG, MULTIGETVERS, udp).");
		    exit(1);
	    }

	    transp = svctcp_create(RPC_ANYSOCK, 0, 0);
	    if (transp == NULL) {
		    fprintf (stderr, "%s", "cannot create tcp service.");
		    exit(1);
	    }
	    if (!svc_register(transp, MULTIGETPROG, MULTIGETVERS, multigetprog_1, IPPROTO_TCP)) {
		    fprintf (stderr, "%s", "unable to register (MULTIGETPROG, MULTIGETVERS, tcp).");
		    exit(1);
	    }

	    svc_run ();
	    fprintf (stderr, "%s", "svc_run returned");
	    exit(1);

    }else if (pid_rpc_demon < 0) {
        fprintf(stderr , "Errore fork\n");
        exit(1);

    }else{ //padre rimane passivo
        signal(SIGCHLD, gestore);
        
        int len,conn_sd;
        struct hostent *client_host;
        for (;;)
        {
            { /* ACCEPT DI CONNESSIONI CON CLIENT -----------------------------------------*/
                len = sizeof(cliaddr);
                if ((conn_sd = accept(listen_sd, (struct sockaddr *)&cliaddr, &len)) < 0)
                {
                    if (errno == EINTR)
                    {
                        perror("Forzo la continuazione della accept");
                        continue;
                    }
                    else
                        exit(1);
                }
            }
            if (fork() == 0)
            { // figlio
                close(listen_sd);
                client_host = gethostbyaddr((char *)&cliaddr.sin_addr, sizeof(cliaddr.sin_addr), AF_INET);
                if (client_host == NULL)
                {
                // Se non c'è nome logico (es. no DNS), usiamo l'indirizzo IP
                    printf("Server (figlio): host client e' %s\n", inet_ntoa(cliaddr.sin_addr));
                }
                else
                {
                    printf("Server (figlio): host client e' %s \n", client_host->h_name);
                }
                {//trasmissione dir
                    int termino = 0,nwrite,nread;
                    DIR *dir;
                    struct dirent *dd;
                    struct stat path_stat;
                    char fileName[LEN_MSG];
                    char buffer[MAXLEN_NOME];
                    int fd;
                    off_t fileSize;
                    while (termino != 1)
                    {
                        int size = 0;
                        if ((nread = read(conn_sd, fileName, LEN_MSG)) < 0)
                        {
                            termino = 1;
                            continue;
                        }
                        printf("Nome direttorio: %s\n", fileName);
                        if ((dir = opendir(fileName)) == NULL)
                        {
                            perror("Apertura direttorio");
                            termino = 1;
                            continue;
                        }
                        printf("Aperto direttorio %s\n", fileName);
                        while ((dd = readdir(dir)) != NULL)
                            if (dd->d_type == DT_REG)
                                size++;
                        rewinddir(dir);
                        if ((nwrite = write(conn_sd, &size, sizeof(int))) < 0)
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
                                if ((nwrite = write(conn_sd, dd->d_name, LEN_MSG)) < 0)
                                {
                                    perror("Invio nome file");
                                    continue;
                                }
                                printf("[OUT] Nome file: %s\n", dd->d_name);
                                if ((nwrite = write(conn_sd, &fileSize, sizeof(off_t))) < 0)
                                {
                                    perror("Invio dimensione file");
                                    continue;
                                }
                                printf("[OUT] Dimensione file: %lo\n", fileSize);
                            
                                printf("[OUT] Inizio trasferimento file %d:%s\n",i, dd->d_name);
                                while((nread = read(fd, buffer, MAXLEN_NOME)) > 0){
                                    if ((nwrite = write(conn_sd, buffer, nread)) < 0)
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
                    close(conn_sd);
                }
            }
        } // figlio
        exit(0);
    } // ciclo for infinito
}