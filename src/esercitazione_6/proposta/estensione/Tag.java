package esercitazione_6.proposta.estensione;

import java.io.Serializable;

public class Tag implements Serializable{
	public String val;

	public Tag(String val) {
		super();
		this.val = val;
	}

	public boolean equals(Tag obj) {
		return this.val.equals(obj.val);
	}
	
}
