package esercitazione_6.proposta.estensione.interfaces;

/**
 * Interfaccia remota di servizio
 */

import java.rmi.Remote;
import java.rmi.RemoteException;


public interface ServerPagineGialle extends Remote {
	 // Richiede una prenotazione
	  public boolean inserisciContatto(int telefono, String indirizzo, String Nome, String Cognome)
	      throws RemoteException;
	  public String stampa()  throws RemoteException;
}