package esercitazione_6.proposta.estensione;

/**
 * ServerCongressoImpl.java
 * 		Implementazione del server
 * */

import java.rmi.Naming;
import java.rmi.RMISecurityManager;
import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.util.Arrays;

import esercitazione_6.proposta.estensione.interfaces.FrontEndClientServer;
import esercitazione_6.proposta.estensione.interfaces.ServerPagineGialle;

public class ServerPagineGialleImpl extends UnicastRemoteObject implements ServerPagineGialle {

	private Contatto[] array;
	public int n_contatti_max = 100;
	public int n_contatti;
	public String name;

	// Costruttore
	public ServerPagineGialleImpl(String server_name) throws RemoteException {
		super();
		this.name = server_name;
		this.array = new Contatto[n_contatti_max];
		this.n_contatti = 0;
	}

	// Richiede una prenotazione
	public boolean inserisciContatto(int telefono, String indirizzo, String nome, String cognome)
			throws RemoteException {

		boolean risultato =false;
		System.out.println("Server Pagine Gialle RMI: richiesta registrazione con parametri");
		System.out.println("telefono   	= " + telefono);
		System.out.println("indirizzo  	= " + indirizzo);
		System.out.println("Nome  		= " + nome);
		System.out.println("Cognome  	= " + cognome);

		Contatto c = new Contatto(telefono, indirizzo, nome, cognome);

		if (c == null || n_contatti >= array.length)
			return risultato;
		
		if(n_contatti<n_contatti_max) {
			array[n_contatti] = c;
			risultato=true;
			n_contatti++;
		}
		return risultato;
	}

	public String stampa() {
		String ris="[ ";
		for (int i = 0; i < n_contatti; i++) {
			ris+=" "+array[i].toString() + (i < n_contatti - 1 ? ", " : "");
		}
		ris+=" ]";
		System.out.println(Arrays.toString(array));
		return ris;
	}

	// Avvio del Server RMI
	public static void main(String[] args) {

		int frontEnd_Port = 1099;
		String frontEnd_Name = "FrontEnd";
		String frontEnd_Host = "localhost";
		String serviceName = "AAA";
		// Controllo dei parametri della riga di comando
		if (args.length != 2 && args.length != 4) {
			System.out.println(
					"Sintassi: ServerPagineGialle_Impl [frontEnd_Host] [frontEnd_Port] [frontEnd_Name] [serviceName]");
			System.exit(1);
		}

		if (args.length == 2) {
			try {
				frontEnd_Port = Integer.parseInt(args[0]);
				serviceName = args[1];
			} catch (Exception e) {
				System.out.println(
						"Sintassi: ServerPagineGialle_Impl [frontEnd_Host] [frontEnd_Port] [frontEnd_Name] [serviceName]");
				System.exit(2);
			}
		}
		if (args.length == 4) {
			try {
				frontEnd_Host = args[0];
				frontEnd_Port = Integer.parseInt(args[1]);
				frontEnd_Name = args[2];
				serviceName = args[3];
			} catch (Exception e) {
				System.out.println(
						"Sintassi: ServerPagineGialle_Impl [frontEnd_Host] [frontEnd_Port] [frontEnd_Name] [serviceName]");
				System.exit(3);
			}
		}

		// Impostazione del SecurityManager
		if (System.getSecurityManager() == null) {
			System.setSecurityManager(new RMISecurityManager());
		}

		// Registrazione del servizio RMI
		String completeRemoteRegistryName = "//" + frontEnd_Host + ":" + frontEnd_Port + "/"
				+ frontEnd_Name;

		try {
			FrontEndClientServer frontEnd = (FrontEndClientServer) Naming
					.lookup(completeRemoteRegistryName);
			ServerPagineGialleImpl serverRMI = new ServerPagineGialleImpl(serviceName);
			frontEnd.registra(serviceName, serverRMI);
			System.out.println("Server Pagine gialle RMI: Servizio \"" + serviceName + "\" registrato");
		} catch (Exception e) {
			System.err.println("Server RMI \"" + serviceName + "\": " + e.getMessage());
			e.printStackTrace();
			System.exit(1);
		}
	}
}