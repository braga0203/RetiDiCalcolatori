package esercitazione_6.proposta.estensione.interfaces;

import java.rmi.RemoteException;

import esercitazione_6.proposta.estensione.Tag;

public interface RegistryRemotoTagServer extends RegistryRemotoTagClient,RegistryRemotoServer {
	public boolean associaTag(String nome_logico_server, Tag tag) throws RemoteException;
}
