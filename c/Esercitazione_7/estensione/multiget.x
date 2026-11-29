/* 
 * operazioni.x
 *	Questo file definisce la struttura Operandi e i relativi metodi remoti.
 * 	Poi si dovra' procedere come segue:
 *  rpcgen operazioni.x --> genera i seguenti file:
 *		1) operazioni.h --> libreria da includere in operazioni_proc.c
 *					e operazioni_client.c.
 *		2) operazioni_xdr.c --> routine di conversione.
 * 		3) operazioni_clnt.c; operazioni_svc.c --> stub C e S.
 */

const LEN_MSG = 256;
const MAXLEN_NOME = 1024;

typedef char Msg_Errore[LEN_MSG];

typedef char Nome_Host<MAXLEN_NOME>;
typedef char Nome_File<MAXLEN_NOME>;

typedef Nome_File Lista_File<>;

struct Endpoint{
	Nome_Host n_host;
	int porta;
};
struct Argomenti_MultiGet_Client_Attivo{
	Nome_File n_dir;
};
struct Argomenti_MultiGet_Client_Passivo{
	Nome_File n_dir;
	Endpoint end_point;
};

struct Buon_Risultato_MultiGet_Client_Attivo {
    Lista_File file_dir;
    Endpoint end_point;
};
union Risultato_MultiGet_Client_Attivo switch (int numero_file){
	case -1:
		Msg_Errore msg;
	default:
		Buon_Risultato_MultiGet_Client_Attivo ris;
};

union Risultato_MultiGet_Client_Passivo switch (int numero_file){
	case -1:
		Msg_Errore msg;
	default:
		Lista_File file_dir;
};

program MULTIGETPROG {
	version MULTIGETVERS {
		Risultato_MultiGet_Client_Attivo MULTIGETCLIENTATTIVO(Argomenti_MultiGet_Client_Attivo) = 1;
		Risultato_MultiGet_Client_Passivo MULTIGETCLIENTPASSIVO(Argomenti_MultiGet_Client_Passivo) = 2;
	} = 1;
} = 0x20000013;


