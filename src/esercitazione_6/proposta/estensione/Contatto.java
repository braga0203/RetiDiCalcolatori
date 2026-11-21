package esercitazione_6.proposta.estensione;

public class Contatto implements Comparable<Contatto>{
	int telefono;
	String indirizzo; 
	String Nome; 
	String Cognome;

	public Contatto(int telefono, String indirizzo, String nome, String cognome) {
		super();
		this.telefono = telefono;
		this.indirizzo = indirizzo;
		Nome = nome;
		Cognome = cognome;
	}

	@Override
	public int compareTo(Contatto o) {
		return Cognome.compareTo(o.Cognome);
	}

	@Override
	public String toString() {
		return "Contatto [telefono=" + telefono + ", indirizzo=" + indirizzo + ", Nome=" + Nome + ", Cognome=" + Cognome
				+ "]";
	}
	
	
}
