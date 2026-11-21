package esercitazione_6.proposta.base;

import java.rmi.Naming;
import java.rmi.RMISecurityManager;
import java.rmi.Remote;
import java.rmi.RemoteException;

import esercitazione_6.proposta.base.interfaces.RegistryRemotoTagServer;

public class RegistryRemotoTagImpl extends RegistryRemotoImpl implements RegistryRemotoTagServer {

	// Tabella: la prima colonna contiene i nomi, la seconda i riferimenti remoti e
	// la terza i tag
	Object[][] relative_tags = new Object[tableSize][1];

	public RegistryRemotoTagImpl() throws RemoteException {
		super();
		for (int i = 0; i < tableSize; i++) {
			relative_tags[i][0] = null;
		}
	}

	@Override
	public synchronized Remote[] cerca(Tag t) throws RemoteException {
		int cont = 0;
		if (t == null)
			return new Remote[0];
		for (int i = 0; i < tableSize; i++)
			if (table[i][0] != null && t.equals((Tag) relative_tags[i][0]))
				cont++;
		Remote[] risultato = new Remote[cont];
		// Ora lo uso come indice per il riempimento
		cont = 0;
		for (int i = 0; i < tableSize; i++) {

			if (table[i][0] != null && t.equals((Tag) relative_tags[i][0])) {
				risultato[cont++] = (Remote) table[i][1];
			}
		}
		return risultato;
	}

	@Override
	public synchronized boolean associaTag(String nome_logico_server, Tag tag) throws RemoteException {
		// TODO Auto-generated method stub
		boolean risultato = false;

		if ((nome_logico_server == null) || (tag == null))
			return risultato;
		for (int i = 0; i < tableSize; i++) {
			if (nome_logico_server.equals((String)table[i][0])) {
				relative_tags[i][0] = tag;
				risultato = true;
			}
		}
		return risultato;
	}


	// Avvio del Server RMI
	public static void main(String[] args) {

		int registryRemotoPort = 1099;
		String registryRemotoHost = "localhost";
		String registryRemotoName = "RegistryRemoto";

		// Controllo dei parametri della riga di comando
		if (args.length != 0 && args.length != 1) {
			System.out.println("Sintassi: ServerImpl [registryPort]");
			System.exit(1);
		}
		if (args.length == 1) {
			try {
				registryRemotoPort = Integer.parseInt(args[0]);
			} catch (Exception e) {
				System.out
						.println("Sintassi: ServerImpl [registryPort], registryPort intero");
				System.exit(2);
			}
		}

		// Impostazione del SecurityManager
		if (System.getSecurityManager() == null)
			System.setSecurityManager(new RMISecurityManager());

		// Registrazione del servizio RMI
		String completeName = "//" + registryRemotoHost + ":" + registryRemotoPort
				+ "/" + registryRemotoName;
		try {
			RegistryRemotoTagImpl serverRMI = new RegistryRemotoTagImpl();
			Naming.rebind(completeName, serverRMI);
			System.out.println("Server RMI: Servizio \"" + registryRemotoName
					+ "\" registrato");
		} catch (Exception e) {
			System.err.println("Server RMI \"" + registryRemotoName + "\": "
					+ e.getMessage());
			e.printStackTrace();
			System.exit(1);
		}
	}
}
