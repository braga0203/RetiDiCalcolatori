package esercitazione_6.proposta.estensione.interfaces;

import java.rmi.Remote;
import java.rmi.RemoteException;


public interface FrontEndRegistryRemoto extends FrontEndClientServer{

	public boolean registraFE(char lim_inf, char lim_sup, Remote riferimento_RR) throws RemoteException ;
}
