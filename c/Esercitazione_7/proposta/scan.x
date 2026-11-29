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
const MAXLEN_LISTA = 8;
const MAXLEN_NOME = 256;
const MAXLEN_MSG = 256;


typedef char Msg_Errore<MAXLEN_MSG>;
typedef char Nome_File<MAXLEN_NOME>;
typedef Nome_File Lista_File<MAXLEN_LISTA>;

struct ArgomentiScanDir{
	Nome_File n_dir;
	int n_soglia;
};

struct Buon_Risultato_Scan_File{
		int n_caratteri;
		int n_parole;
		int n_linee;
};
union Risultato_Scan_File switch (int errno)
{
	case 0: Buon_Risultato_Scan_File ris;
	default: Msg_Errore msg;
};

union Risultato_Scan_Dir switch (int numero_file){
	case -1:
		Msg_Errore msg;
	default:
		Lista_File file_dir;
};


program SCANPROG {
	version SCANVERS {
		Risultato_Scan_File FILESCAN(Nome_File) = 1;
		Risultato_Scan_Dir DIRSCAN(ArgomentiScanDir) = 2;
	} = 1;
} = 0x20000013;


