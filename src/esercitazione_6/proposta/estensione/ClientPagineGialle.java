package esercitazione_6.proposta.estensione;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.rmi.Naming;
import java.rmi.RMISecurityManager;
import java.rmi.RemoteException;

import esercitazione_6.proposta.estensione.interfaces.FrontEndRegistryRemoto;
import esercitazione_6.proposta.estensione.interfaces.ServerPagineGialle;

public class ClientPagineGialle {

	// Avvio del Client RMI
	public static void main(String[] args) {
		BufferedReader stdIn = new BufferedReader(new InputStreamReader(System.in));

		int frontEnd_Port = 1099;
		String frontEnd_Name = "FrontEnd";
		String frontEnd_Host = "localhost";
		// Controllo dei parametri della riga di comando
		if (args.length != 2 && args.length != 3) {
			System.out.println("Sintassi: Client Pagine Gialle [frontEnd_Host] [frontEnd_Port] [frontEnd_Name]");
			System.exit(1);
		}

		if (args.length == 1) {
			try {
				frontEnd_Port = Integer.parseInt(args[0]);
			} catch (Exception e) {
				System.out.println(
						"Sintassi: Client Pagine Gialle [frontEnd_Host] [frontEnd_Port] [frontEnd_Name] [serviceName]");
				System.exit(2);
			}
		}
		if (args.length == 3) {
			try {
				frontEnd_Host = args[0];
				frontEnd_Port = Integer.parseInt(args[1]);
				frontEnd_Name = args[2];
			} catch (Exception e) {
				System.out.println(
						"Sintassi: Client Pagine Gialle [frontEnd_Host] [frontEnd_Port] [frontEnd_Name] [serviceName]");
				System.exit(3);
			}
		}

		// Impostazione del SecurityManager
		if (System.getSecurityManager() == null) {
			System.setSecurityManager(new RMISecurityManager());
		}

		try {

			String completeFrontEnd = "//" + frontEnd_Host + ":" + frontEnd_Port + "/" + frontEnd_Name;
			FrontEndRegistryRemoto frontEnd = (FrontEndRegistryRemoto) Naming.lookup(completeFrontEnd);

			String serverName = null;

			System.out.println("\nNome server PagineGialle");

			System.out.println("\nRichieste di servizio fino a fine file");

			String service;
			System.out.print("Servizio (P=inserisci_contatto,G=ottieni_conttati,C=cambia_server): ");
			ServerPagineGialle serverRMI = null;
			while ((service = stdIn.readLine()) != null) {

				if (service.equals("G")) {
					if (serverRMI == null) {
						System.out.println("Prima di fare put o get selezionare Server");

						System.out.print("Servizio (P=inserisci_contatto,G=ottieni_conttati,C=cambia_server): ");
						continue;
					}
					String ris=serverRMI.stampa();
					System.out.println("Stampa:");
					System.out.println(ris);
				} // R
				else if (service.equals("P")) {
					if (serverRMI == null) {
						System.out.println("Prima di fare put o get selezionare Server");

						System.out.print("Servizio (P=inserisci_contatto,G=ottieni_conttati,C=cambia_server): ");
						continue;
					}
					int telefono = -1;
					boolean ok = false;
					System.out.print("Telefono (solo numeri)? ");
					while (!ok) {
						try {
							telefono = Integer.parseInt(stdIn.readLine().trim());
							if (telefono < 0) {
								System.out.println("Numero di telefono non valido.");
								System.out.print("Telefono (solo numeri)? ");
								continue;
							}
							ok = true;
						} catch (NumberFormatException e) {
							System.out.println("Formato non valido, inserire solo cifre intere.");
							System.out.print("Telefono (solo numeri)? ");
						}
					}

					// 2. Acquisizione indirizzo (non vuoto)
					String indirizzo = null;
					ok = false;
					System.out.print("Indirizzo? ");
					while (!ok) {
						indirizzo = stdIn.readLine();
						if (indirizzo == null || indirizzo.trim().isEmpty()) {
							System.out.println("L'indirizzo non può essere vuoto.");
							System.out.print("Indirizzo? ");
							continue;
						}
						ok = true;
					}

					// 3. Acquisizione nome
					String nome = null;
					ok = false;
					System.out.print("Nome? ");
					while (!ok) {
						nome = stdIn.readLine();
						if (nome == null || nome.trim().isEmpty()) {
							System.out.println("Il nome non può essere vuoto.");
							System.out.print("Nome? ");
							continue;
						}
						ok = true;
					}

					// 4. Acquisizione cognome
					String cognome = null;
					ok = false;
					System.out.print("Cognome? ");
					while (!ok) {
						cognome = stdIn.readLine();
						if (cognome == null || cognome.trim().isEmpty()) {
							System.out.println("Il cognome non può essere vuoto.");
							System.out.print("Cognome? ");
							continue;
						}
						ok = true;
					}

					// 5. Invocazione del metodo remoto RMI
					try {
						if (serverRMI.inserisciContatto(telefono, indirizzo, nome, cognome)) {
							System.out.println("Contatto (" + cognome + " " + nome + ") inserito con successo!");
						} else {
							System.out.println("Errore: Impossibile inserire il contatto (rubrica piena).");
						}
					} catch (RemoteException e) {
						System.out.println(
								"Errore remoto durante l'inserimento: iniziali del cognome non corrispondenti al server o errore di rete.");
					}
				} else if (service.equals("C")) {
					String nome_server = null;
					boolean ok = false;
					System.out.print("Nome server(XXX)? ");
					while (!ok) {
						nome_server = stdIn.readLine();
						if (nome_server == null || nome_server.trim().isEmpty()) {
							System.out.println("Il Nome server non può essere vuoto.");
							System.out.print("Nome server? ");
							continue;
						}
						ok = true;
					}
					serverRMI = (ServerPagineGialle) frontEnd.cercaFE(nome_server);
					System.out.println("Servizio rmi: "+serverRMI);

				} else
					System.out.println("Servizio non disponibile");
				System.out.print("Servizio (P=inserisci_contatto,G=ottieni_conttati,C=cambia_server): ");

			}
			
			// !EOF richieste utente
		} catch (Exception e) {
			System.err.println("ClientRMI: " + e.getMessage());
			e.printStackTrace();
			System.exit(2);
		}
	}
}
