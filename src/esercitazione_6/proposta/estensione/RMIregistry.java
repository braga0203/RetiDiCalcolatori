package esercitazione_6.proposta.estensione;

import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;

public class RMIregistry {

    public static void main(String[] args) {
        int port = 1099; // Porta di default per RMI

        if (args.length > 0) { //Porta selezionata
            try {
                port = Integer.parseInt(args[0]);
            } catch (NumberFormatException e) {
                System.err.println("Porta non valida, utilizzo la porta di default: " + port);
            }
        }

        try {
        	// Avvia il registro RMI direttamente nell'applicazione Java
            Registry registry = LocateRegistry.createRegistry(port);
            System.out.println("RMI Registry avviato sulla porta " + port);

            // Istanziazione e rebind dell'oggetto remoto
             RegistryRemotoTagImpl server = new RegistryRemotoTagImpl();
             registry.rebind("NomeServizio", server); //NAME SERVICE
            
        } catch (Exception e) {
            System.err.println("Errore durante l'avvio del RMI Registry: " + e.getMessage());
            e.printStackTrace();
        }
    }
}