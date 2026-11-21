package esercitazione_6.proposta.base.interfaces;

import java.rmi.RemoteException;

import esercitazione_6.proposta.base.Tag;

public interface RegistryRemotoTagServer extends RegistryRemotoServer,RegistryRemotoTagClient {
	public boolean associaTag(String nome_logico_server, Tag tag) throws RemoteException;
}
