package esercitazione_6.proposta.base.interfaces;

/**
 * Interfaccia remota di servizio
 */

import java.rmi.Remote;
import java.rmi.RemoteException;

import esercitazione_6.proposta.base.Programma;

public interface ServerCongresso extends Remote {
	int registrazione(int giorno, String sessione, String speaker) throws RemoteException;

	Programma programma(int giorno) throws RemoteException;
}