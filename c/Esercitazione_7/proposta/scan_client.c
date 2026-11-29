/* operazioni_client.c
 *
 */

#include "scan.h"
#include <rpc/rpc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FILE_NAME_SIZE 256
#define COMANDO "scan_client host \n"

int main(int argc, char *argv[]) {

    int nread=0;
    CLIENT  *cl;

    Nome_File file;
    Risultato_Scan_Dir *ris_dir;
    Risultato_Scan_File *ris_file;  
    ArgomentiScanDir arg;
    char    *server;
    char    s[2];
    char nome_file[FILE_NAME_SIZE];
    int soglia;
    if (argc != 2) {
        fprintf(stderr, COMANDO);
        exit(1);
    }
    server = argv[1];
    
    if ((cl = clnt_create(server, SCANPROG, SCANVERS, "tcp")) == NULL) {
        clnt_pcreateerror(server);
        exit(1);
    }
    nread=1;
    size_t lung;
    fprintf(stdout,"Servizio (D = scan directory, F = scan file, EOF = end):\n");
    while(nread && scanf("%1s",s)==1){
        switch (s[0]){
            case 'F':
                fprintf(stdout,"Nome file(EOF = end):\n");
                if((nread=scanf("%255s",nome_file))==EOF)
                    break;
                lung=strnlen(nome_file,FILE_NAME_SIZE);
                file.Nome_File_val          = (char *)malloc(lung+1);
                file.Nome_File_val[lung]    = '\0';
                memcpy(file.Nome_File_val,nome_file,lung);

                printf("Controllo: %s",file.Nome_File_val);
                file.Nome_File_len = strnlen(nome_file,FILE_NAME_SIZE);
                ris_file    = filescan_1(&file,cl);
                printf("Risultato scan:\n");
                printf("Nome file:  %s\n",file.Nome_File_val);
                printf("Codice: %d\n",ris_file->errno);
                if(ris_file->errno==0){
                printf("Risultato scan file: \n");
                printf("Numero caratteri: %d; Numero parole: %d; Numero linee: %d\n",
                    ris_file->Risultato_Scan_File_u.ris.n_caratteri,
                    ris_file->Risultato_Scan_File_u.ris.n_parole,
                    ris_file->Risultato_Scan_File_u.ris.n_linee);
                }else{
                    printf("Messaggio di errore: %s\n",ris_file->Risultato_Scan_File_u.msg.Msg_Errore_val);
                }
                break;

            case 'D':
                fprintf(stdout,"Nome directory(EOF = end):\n");
                if((nread=scanf("%255s",nome_file))==EOF)
                    break;
                fprintf(stdout,"Numero soglia(EOF = end):\n");
                if((nread=scanf("%d",&soglia))==EOF)
                    break;

                lung=strnlen(nome_file,FILE_NAME_SIZE);
                file.Nome_File_val          = (char *)malloc(lung+1);
                file.Nome_File_val[lung]    = '\0';
                memcpy(file.Nome_File_val,nome_file,lung);

                arg.n_dir=file;
                arg.n_soglia=soglia;
                
                ris_dir    = dirscan_1(&arg,cl);
                if (ris_dir == NULL) {
                    clnt_perror(cl, "dirscan");
                    break;
                }
                
                fprintf(stdout,"Controllo dopo chiamata:\n");
                printf("Risultato scan: \n");
                printf("Nome directory:  %s\n",file.Nome_File_val);

                if(ris_dir->numero_file==-1){
                    printf("Codice errore: %d\n",ris_dir->numero_file);
                    printf("Messaggio di errore: %s\n",ris_dir->Risultato_Scan_Dir_u.msg.Msg_Errore_val);
                }
                else{
                    printf("Numero file: %d\n",ris_dir->numero_file);
                    printf("Lista file [Nome_file]:\n");
                    for(int i=0;i<ris_dir->numero_file;i++){
                        file = ris_dir->Risultato_Scan_Dir_u.file_dir.Lista_File_val[i];
                        printf("[%.*s],",(int)file.Nome_File_len,file.Nome_File_val);
                    }
                }
                break;
            default:
            
                fprintf(stdout,"Servizio (D = scan directory, F = scan file, EOF = end):\n");
                continue;
        }
        fprintf(stdout,"Servizio (D = scan directory, F = scan file, EOF = end):\n");
    }
    //exit
    clnt_destroy(cl);
}
