package esercitazione_6.proposta.estensione.interfaces;

import java.rmi.Remote;
import java.rmi.RemoteException;

import esercitazione_6.proposta.estensione.Tag;

public interface RegistryRemotoTagClient extends Remote {

	public Remote[] cerca(Tag t) throws RemoteException;
}
