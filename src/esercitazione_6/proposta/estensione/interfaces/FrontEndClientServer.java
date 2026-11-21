package esercitazione_6.proposta.estensione.interfaces;

import java.rmi.Remote;
import java.rmi.RemoteException;

public interface FrontEndClientServer extends Remote {

	public Remote cercaFE(String nomeLogico) throws RemoteException;
	public boolean registra(String nomeLogico, Remote riferimento) throws RemoteException;
}
