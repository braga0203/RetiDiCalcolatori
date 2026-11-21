package esercitazione_6.proposta.base.interfaces;

import java.rmi.Remote;
import java.rmi.RemoteException;

import esercitazione_6.proposta.base.Tag;

public interface RegistryRemotoTagClient extends RegistryRemotoClient {

	public Remote[] cerca(Tag t) throws RemoteException;
}
