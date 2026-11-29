
#include<iostream>

using namespace std;

class Bilet {
private:
	float tarif = 0;

public:
	Bilet() {}

	Bilet(float tarif) {
		this->tarif = tarif;
	}

	float getTarif() {
		return this->tarif;
	}
};

class Excursie {
private:
	Bilet* bilete;
	int nrBilete;
	string locatie;

public:
	Excursie(int nrB, string loc,
		float* tarife) {
		this->nrBilete = nrB;
		this->locatie = loc;
		this->bilete = new Bilet[nrB];
		for (int i = 0; i < nrB; i++)
		{
			this->bilete[i] = Bilet(tarife[i]);
		}

	}

	Bilet& operator[](int index) {
		if (index >= 0 && index < this->nrBilete) {
			return this->bilete[index];
		}
		else {
			throw "Index-ul este in afara intervalului!";
		}
	}

	string getLocatie() {
		return this->locatie;
	}

	Excursie(const Excursie& e) {
		this->nrBilete = e.nrBilete;
		this->locatie = e.locatie;
		if (e.bilete != nullptr) {
			this->bilete = new Bilet[e.nrBilete];
			for (int i = 0; i < e.nrBilete; i++)
			{
				this->bilete[i] = e.bilete[i];
			}
		}
		else {
			this->bilete = nullptr;
		}
	}

	~Excursie() {
		if (this->bilete != nullptr) {
			delete[] this->bilete;
		}
	}

};

void main() {
	float* tarife = new float[3] {250, 420, 650};
	Excursie e1(3, "Roma", tarife);
	cout << endl << "Tariful primului bilet pentru "
		<< e1.getLocatie() << " este de "
		<< e1[0].getTarif() << " lei.";

	delete[] tarife;

	Excursie e2 = e1;

	cout << endl << "Tariful pentru al doilea bilet pentru "
		<< e2.getLocatie() << " este de "
		<< e2[1].getTarif() << " lei.";
}
