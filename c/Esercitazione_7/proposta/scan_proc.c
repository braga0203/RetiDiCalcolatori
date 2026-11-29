/* operazioni_proc.c
 * 	+implementazione delle procedure remote: "somma" e "moltiplicazione".
 *	+include operazioni.h.
 */

#include "scan.h"
#include <rpc/rpc.h>
#include <stdio.h>
#include <fcntl.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#define BUFFER_SIZE 256
#define MAX_SIZE_LISTA 8
#define LOG_FILE "scan_server.log"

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

Risultato_Scan_File  *filescan_1_svc(Nome_File * file, struct svc_req *rp) {
    
    static Risultato_Scan_File ris;
    xdr_free((xdrproc_t)xdr_Risultato_Scan_File, (char *)&ris);
    int     fd,         nread;
    int     n_chars,    n_words,   n_rows;
    char    previous_char;
    char    buffer[BUFFER_SIZE];
    
    char *  nome_file= file->Nome_File_val;
    
    if (nome_file == NULL) {
        ris.errno = 1;
        ris.Risultato_Scan_File_u.msg.Msg_Errore_val = strdup("Nome file NULL");
        ris.Risultato_Scan_File_u.msg.Msg_Errore_len = strlen(ris.Risultato_Scan_File_u.msg.Msg_Errore_val);
        return (&ris);
    }
    
    nome_file[file->Nome_File_len]='\0';
    log_message("Nome file ricevuto: %s\n", nome_file);

    if((fd=open(nome_file,O_RDONLY,0644))<0){
        log_message("Errore open: %s\n", nome_file);
        ris.errno=1;
        ris.Risultato_Scan_File_u.msg.Msg_Errore_val = strdup("File non si apre");
        ris.Risultato_Scan_File_u.msg.Msg_Errore_len = strlen(ris.Risultato_Scan_File_u.msg.Msg_Errore_val);
        return (&ris);
    }
    
    n_chars = n_words = n_rows = 0;
    previous_char   = ' ';

    while((nread=read(fd,buffer,BUFFER_SIZE))>0){
        for(int i=0;i<nread;i++){
            if(i!=0)
                previous_char   = buffer[i-1];
            switch (buffer[i]){
                case '\n':
                    n_rows++;
                case ' ':
                    if(previous_char!=' '&&previous_char!='\n')
                        n_words++;
                    break;
                default:
                    n_chars++;
                    break;
            }
        }
    }
    if(nread<0){
        close(fd);
        log_message("Errore read: %s\n", nome_file);
        ris.errno=2;
        ris.Risultato_Scan_File_u.msg.Msg_Errore_val = strdup("Errore in lettura del file");
        ris.Risultato_Scan_File_u.msg.Msg_Errore_len = strlen(ris.Risultato_Scan_File_u.msg.Msg_Errore_val);
        return (&ris);
    }
    close(fd);
    ris.errno=0;
    ris.Risultato_Scan_File_u.ris.n_caratteri   = n_chars;
    ris.Risultato_Scan_File_u.ris.n_parole      = n_words;
    ris.Risultato_Scan_File_u.ris.n_linee       = n_rows;
    log_message("Risultato File Scan: codice %d, caratteri %d, parole %d, righe %d\n",
        0, n_chars, n_words, n_rows);
    return (&ris);
}

Risultato_Scan_Dir * dirscan_1_svc(ArgomentiScanDir *arg, struct svc_req *rp) {
  

    static Risultato_Scan_Dir ris;
    xdr_free((xdrproc_t)xdr_Risultato_Scan_Dir, (char *)&ris);
    int fd;
    Nome_File r;
    Nome_File* lf;
    int n_file;
    
    DIR *dir;
    struct dirent *dd;
    struct stat path_stat;

    char nome_dir_buffer[MAXLEN_NOME + 1];

    if (arg == NULL || arg->n_dir.Nome_File_val == NULL ||
        arg->n_dir.Nome_File_len > MAXLEN_NOME) {
        ris.numero_file = -1;
        
        ris.Risultato_Scan_Dir_u.msg.Msg_Errore_val = strdup("Nome directory NULL");
        ris.Risultato_Scan_Dir_u.msg.Msg_Errore_len = strlen(ris.Risultato_Scan_Dir_u.msg.Msg_Errore_val);
        return (&ris);
    }
    memcpy(nome_dir_buffer, arg->n_dir.Nome_File_val, arg->n_dir.Nome_File_len);
    nome_dir_buffer[arg->n_dir.Nome_File_len] = '\0';
    char *nome_dir = nome_dir_buffer;
    log_message("Directory richiesta: %s\n", nome_dir);
    

    if ((dir = opendir(nome_dir)) == NULL){
        log_message("Errore opendir: %s\n", nome_dir);
        
        ris.numero_file=-1;
        ris.Risultato_Scan_Dir_u.msg.Msg_Errore_val = strdup("Direttorio non si apre");
        ris.Risultato_Scan_Dir_u.msg.Msg_Errore_len = strlen(ris.Risultato_Scan_Dir_u.msg.Msg_Errore_val);
        return(&ris);
    }
    log_message("Directory si apre: %s\n", nome_dir);
    

    ris.Risultato_Scan_Dir_u.file_dir.Lista_File_val = malloc(sizeof(Nome_File) * MAXLEN_LISTA);
    if (ris.Risultato_Scan_Dir_u.file_dir.Lista_File_val == NULL) {
        closedir(dir);
        ris.numero_file = -1;
        ris.Risultato_Scan_Dir_u.msg.Msg_Errore_val = strdup("Errore allocazione server");
        ris.Risultato_Scan_Dir_u.msg.Msg_Errore_len = strlen(ris.Risultato_Scan_Dir_u.msg.Msg_Errore_val);
        return (&ris);
    }

    n_file=0;
    lf=ris.Risultato_Scan_Dir_u.file_dir.Lista_File_val;
    size_t l_nome;
    log_message("Cerco nel direttorio file piu lunghi di %d\n", arg->n_soglia);
    
    while ((dd = readdir(dir)) != NULL){
        if (dd->d_type == DT_REG){
            if ((fd = openat(dirfd(dir), dd->d_name, O_RDONLY)) < 0){
                log_message("Non riesco ad aprire file %s, procedo\n", dd->d_name);
                
                continue;
            }
            fstat(fd, &path_stat);
            if(path_stat.st_size > arg->n_soglia && n_file<MAXLEN_LISTA){
                l_nome=strlen(dd->d_name);
                lf[n_file].Nome_File_val = malloc(l_nome + 1);
                strcpy(lf[n_file].Nome_File_val,dd->d_name);
                lf[n_file].Nome_File_len=l_nome;
                log_message("Inserisco lista file: %s lung %ld\n",
                    lf[n_file].Nome_File_val, (long)path_stat.st_size);
                
                n_file++;
            }
            close(fd);
        }
    }
    closedir(dir);
    log_message("Directory scan completato: %d file\n", n_file);
    
    ris.numero_file=n_file;
    ris.Risultato_Scan_Dir_u.file_dir.Lista_File_len=n_file;
    return (&ris);
}