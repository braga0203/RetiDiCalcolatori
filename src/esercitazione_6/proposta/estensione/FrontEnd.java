package esercitazione_6.proposta.estensione;

import java.net.MalformedURLException;
import java.rmi.Naming;
import java.rmi.NotBoundException;
import java.rmi.RMISecurityManager;
import java.rmi.Remote;
import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;

import esercitazione_6.proposta.estensione.interfaces.FrontEndRegistryRemoto;
import esercitazione_6.proposta.estensione.interfaces.RegistryRemotoTagServer;


public class FrontEnd extends UnicastRemoteObject implements FrontEndRegistryRemoto{
	
	final int a='a';
	final int z='z';
	final int tableSize = 100;
	// Tabella: la prima colonna contiene i nomi, la seconda i riferimenti remoti
	Object[][] table_RR = new Object[z-a][tableSize];
	
	protected FrontEnd() throws RemoteException {
		super();
		for(int i=0;i<(z-a);i++) 
			for(int j=0;j<tableSize;j++) 
				this.table_RR[i][j]=null;
			
	}

	@Override
	public boolean registra(String nomeLogico, Remote riferimento) throws RemoteException {
		boolean risultato=false;
		char firstChar = Character.toLowerCase(nomeLogico.charAt(0));
		if(firstChar<'a' || firstChar >'z') {
			System.out.println("[regista("+nomeLogico.toLowerCase().toCharArray()[0]+",...)]: formattazione errata primo char");
			return risultato;
		}
		int idx=firstChar-'a';
		for(int i=0;i<tableSize;i++) {
			if(table_RR[idx][i]!=null) {
				try {
					RegistryRemotoTagServer registryRemoto = 
							(RegistryRemotoTagServer) table_RR[idx][i];
					risultato = registryRemoto.aggiungi(nomeLogico, riferimento);
				} catch (RemoteException  e) {
					System.out.println("[registara("+nomeLogico+",...)]: errore nel reperimento di RegistryRemoto");
					e.printStackTrace();
				}
			}
		}
		return risultato;
	}

	@Override
	public boolean registraFE(char lim_inf, char lim_sup, Remote riferimento_RR) throws RemoteException {
		boolean risultato=false;
		if(lim_inf<'a' || lim_sup >'z') {
			System.out.println("[registraFE("+lim_inf+", "+lim_sup+", ... )]: formattazione errata primo char");
			return risultato;
		}
		int idx=lim_inf-'a';
		int marg=lim_sup-'a'+1;
		for(int i=idx;i<marg;i++) {
			for(int j =0;j<tableSize;j++) {
				if(table_RR[i][j]==null) {

					table_RR[i][j]=riferimento_RR;
					risultato=true;
					break;
				}
			}
		}
		return risultato;
	}
	
	@Override
	public Remote cercaFE(String nomeLogico) throws RemoteException {
		Remote risultato=null;

		char firstChar = Character.toLowerCase(nomeLogico.charAt(0));
		if(firstChar<'a' || firstChar >'z') {
			System.out.println("[cercaFE("+Character.toLowerCase(nomeLogico.charAt(0))+")]: formattazione errata primo char");
			return risultato;
		}

		int idx=firstChar-'a';
		for(int i=0;i<tableSize;i++) {
			if(table_RR[idx][i]!=null) {
				try {
					System.out.println("Ricerca di "+nomeLogico);
					RegistryRemotoTagServer registryRemoto = 
							(RegistryRemotoTagServer)table_RR[idx][i];
					risultato = registryRemoto.cerca(nomeLogico);
					System.out.println("Risultato:"+risultato);
				} catch (RemoteException e) {
					System.out.println("[cercaFE("+nomeLogico+")]: errore nel reperimento di RegistryRemoto");
					e.printStackTrace();
				}
			}
		}
		return risultato;
	}


	public static void main(String[] args) {

		int frontEndPort = 1099;
		String frontEndHost = "localhost";
		String frontEndName = "FrontEnd";

		// Controllo dei parametri della riga di comando
		if (args.length != 0 && args.length != 1) {
			System.out.println("Sintassi: FrontEnd [registryPort]");
			System.exit(1);
		}
		if (args.length == 1) {
			try {
				 frontEndPort = Integer.parseInt(args[0]);
			} catch (Exception e) {
				System.out
						.println("Sintassi: FrontEnd [registryPort], registryPort intero");
				System.exit(2);
			}
		}

		// Impostazione del SecurityManager
		if (System.getSecurityManager() == null)
			System.setSecurityManager(new RMISecurityManager());

		// Registrazione del frontEnd RMI
		String completeName = "//" + frontEndHost + ":" + frontEndPort
				+ "/" + frontEndName;
		try {
			FrontEnd serverRMI = new FrontEnd();
			Naming.rebind(completeName, serverRMI);
			System.out.println("Server RMI: Servizio \"" + frontEndName
					+ "\" registrato");
		} catch (Exception e) {
			System.err.println("Server RMI \"" + frontEndName + "\": "
					+ e.getMessage());
			e.printStackTrace();
			System.exit(1);
		}
	}


	
}
