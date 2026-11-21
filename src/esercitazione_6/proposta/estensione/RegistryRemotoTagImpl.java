package esercitazione_6.proposta.estensione;

import java.rmi.Naming;
import java.rmi.RMISecurityManager;
import java.rmi.Remote;
import java.rmi.RemoteException;
import java.util.Arrays;

import esercitazione_6.proposta.estensione.RegistryRemotoTagImpl;
import esercitazione_6.proposta.estensione.interfaces.FrontEndRegistryRemoto;
import esercitazione_6.proposta.estensione.interfaces.RegistryRemotoTagServer;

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

		int FrontHand_port = 1099;
		String FrontHand_Host = "localhost";
		String FrontHandservice_Name = "FrontEnd";
		String serviceName = "RegistroRemoto";
		int lim_inf=-1;
		int lim_sup=-1;
		// Controllo dei parametri della riga di comando
		//System.out.println(Arrays.toString(args));
		if (args.length != 2 && args.length != 5) {
			System.out.println("Sintassi: RegistryRemotoTagImpl [FrontHandHost] [FrontHandPort] [FrontHandservice_Name] [char_lim_inferiore] [char_lim_superiore]");
			System.exit(1);
		}
		if (args.length == 2) {
			try {
				lim_inf = Integer.parseInt(args[0]);
				lim_sup = Integer.parseInt(args[1]);
			} catch (Exception e) {
				System.out.println("Sintassi: RegistryRemotoTagImpl [FrontHandHost] [FrontHandPort] [FrontHandservice_Name] [char_lim_inferiore] [char_lim_superiore]");
				System.exit(2);
			}
		}
		if (args.length == 5) {
			try {
				FrontHand_Host = args[0];
				FrontHand_port = Integer.parseInt(args[1]);
				FrontHandservice_Name = args[2];
				lim_inf = (int)args[3].toCharArray()[0];
				lim_sup = (int)args[4].toCharArray()[0];
			} catch (Exception e) {
				System.out.println("Sintassi: RegistryRemotoTagImpl [FrontHandHost] [FrontHandPort] [FrontHandservice_Name] [char_lim_inferiore] [char_lim_superiore]");
				System.exit(3);
			}
		}

		// Impostazione del SecurityManager
		if (System.getSecurityManager() == null)
			System.setSecurityManager(new RMISecurityManager());


		// Registrazione del servizio RMI
		String completeName = "//" +FrontHand_Host + ":" + FrontHand_port
				+ "/" + FrontHandservice_Name;
	    try {
	    	FrontEndRegistryRemoto FrontEnd = (FrontEndRegistryRemoto) Naming
	          .lookup(completeName);
	    	RegistryRemotoTagImpl RegistryRemoto_Distribuito = new RegistryRemotoTagImpl();
	    	FrontEnd.registraFE((char)lim_inf,(char) lim_sup,RegistryRemoto_Distribuito);
	    	System.out.println("Register Remoto Distribuito: Register \"" + serviceName
	          + "\" registrato");
	    } catch (Exception e) {
	      System.err.println("Register Remoto RMI \"" + serviceName + "\": "
	          + e.getMessage());
	      e.printStackTrace();
	      System.exit(1);
	    }
		
	}
}
