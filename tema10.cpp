#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
#include<cstring>
#include<fstream>
using namespace std;
class Carte {
protected:
	const int id;
	string titlu;
	float pret;
	int nrCapitole;
	float* paginiPerCapitol;
public:
	static int nrCarti;

	Carte():id(++nrCarti) {
		this->titlu = "necunoscut";
		this->pret = 0;
		this->nrCapitole = 0;
		this->paginiPerCapitol = nullptr;
	}

	Carte(int id, string titlu, float pret,
		int nrCaptiole, float* paginiPerCapitol) :id(id) {
		this->titlu = titlu;
		this->pret = pret;
		this->nrCapitole = nrCaptiole;
		this->paginiPerCapitol = new float[this->nrCapitole];
		for (int i = 0;i < this->nrCapitole;i++) {
			this->paginiPerCapitol[i] = paginiPerCapitol[i];
		}
		nrCarti++;
	}

	Carte(const Carte& c) :id(++nrCarti) {
		this->titlu = c.titlu;
		this->pret = c.pret;
		this->nrCapitole = c.nrCapitole;
		if (c.paginiPerCapitol != nullptr) {
			this->paginiPerCapitol = new float[c.nrCapitole];
			for (int i = 0;i < c.nrCapitole;i++)
				this->paginiPerCapitol[i] = c.paginiPerCapitol[i];
		}
		else this->paginiPerCapitol = nullptr;
	}

	~Carte() {
		if (this->paginiPerCapitol != nullptr) delete[] this->paginiPerCapitol;
	}

	void operator=(const Carte& c) {
		this->titlu = c.titlu;
		this->pret = c.pret;
		this->nrCapitole = c.nrCapitole;
		if (this->paginiPerCapitol != nullptr) {
			delete[] this->paginiPerCapitol;
			this->paginiPerCapitol = nullptr;
		}
		if (c.paginiPerCapitol != nullptr) {
			this->paginiPerCapitol = new float[c.nrCapitole];
			for (int i = 0;i < c.nrCapitole;i++)
				this->paginiPerCapitol[i] = c.paginiPerCapitol[i];
		}
		else this->paginiPerCapitol = nullptr;
	}

	void afisare() {
		cout << endl << "ID: " << this->id;
		cout << endl << "Titlu: " << this->titlu;
		cout << endl << "Pret: " << this->pret;
		cout << endl << "Nr capitole: " << this->nrCapitole;
		if (this->nrCapitole > 0) {
			cout << endl << "Pagini per CAP: ";
			for (int i = 0;i < this->nrCapitole - 1;i++) {
				cout << paginiPerCapitol[i] << '  ';
			}
			cout << this->paginiPerCapitol[this->nrCapitole - 1];
		}
	}

	///get si set nrCap, pagperCAP.
	int getNrCap() {
		return this->nrCapitole;
	}

	void setNrCap(int nrcapn) {
		if (nrcapn > 0) this->nrCapitole = nrcapn;
	}

	float* getPagPerCap() {
		float* vector = new float[this->nrCapitole];
		for (int i = 0;i < this->nrCapitole;i++) {
			vector[i] = this->paginiPerCapitol[i];
		}
		return vector;
	}

	void setPagPerCap(float* vector, int nrC) {
		setNrCap(nrC);
		if (this->paginiPerCapitol != nullptr) delete[] this->paginiPerCapitol;
		this->paginiPerCapitol = new float[this->nrCapitole];
		for (int i = 0;i < this->nrCapitole;i++) {
			this->paginiPerCapitol[i] = vector[i];
		}
		delete[] vector;
	}

	/*
		operator() care primește un float și returnează pret plus valoarea.
		explicit operator int() care returnează nrCapitole.*/
	void operator+=(float adunat) {
		this->pret += adunat;
	}

	bool operator<(const Carte& c) {
		return this->nrCapitole < c.nrCapitole;
	}

	float& operator[](int index) {
		if (index >= 0 && index <= this->nrCapitole) {
			return this->paginiPerCapitol[index];
		}
		else throw "INVALID";
	}

	bool operator!(){
		return this->pret > 0;
	}

	Carte operator++(int) {
		Carte copie = *this;
		this->pret++;
		return copie;
	}

	Carte operator++() {
		this->pret++;
		return *this;
	}

	float operator()(float valoare) {
		return this->pret + valoare;
	}

	explicit operator int() {
		return this->nrCapitole;
	}

	friend void operator<<(ostream& out, Carte c) {
		out << endl << "ID: " << c.id;
		out << endl << "titlu: " << c.titlu;
		out << endl << "PRET: " << c.pret;
		out<<endl<< "Nr capitole: " << c.nrCapitole;
		if (c.paginiPerCapitol != nullptr) {
			out << endl << "pag per cap: ";
			for (int i = 0;i < c.nrCapitole;i++) {
				out << c.paginiPerCapitol[i] << '  ';
			}
		}
	}

	friend void operator>>(istream& in, Carte& c) {
		cout << endl << "Titlu: ";
		in >> c.titlu;

		cout << endl << "Pret: ";
		in >> c.pret;

		cout << endl << "Nr capitole: ";
		in >> c.nrCapitole;

		if (c.paginiPerCapitol != nullptr) {
			delete[] c.paginiPerCapitol;
			c.paginiPerCapitol = nullptr;
		}

		if (c.nrCapitole > 0) {
			c.paginiPerCapitol = new float[c.nrCapitole];
			for (int i = 0; i < c.nrCapitole; i++) {
				cout << endl << "paginiPerCapitol[" << i << "]: ";
				in >> c.paginiPerCapitol[i];
			}
		}
	}

	friend void operator<<(fstream& outFILE, Carte c) {
		outFILE << c.titlu << endl;
		outFILE << c.pret << endl;
		outFILE << c.nrCapitole << endl;
		for (int i = 0;i < c.nrCapitole;i++) {
			outFILE << c.paginiPerCapitol[i] << ' , ' << endl;
		}
	}
	
	// de retinut daca am const il afisez doar in operatorul<< nu si n fisiere;
	// la citire la fisier + normal verifici 
	// la vector si vector de cuv
	friend void operator>>(ifstream& inFILE, Carte& c) {
		inFILE >> c.titlu;
		inFILE >> c.pret;
		inFILE >> c.nrCapitole;
		if (c.paginiPerCapitol != nullptr) {
			delete[] c.paginiPerCapitol;
			c.paginiPerCapitol = nullptr;
		}
		if (c.nrCapitole > 0) {
			c.paginiPerCapitol = new float[c.nrCapitole];
			for (int i = 0;i < c.nrCapitole;i++)
				inFILE >> c.paginiPerCapitol[i];
		}
	}
};

int Carte::nrCarti = 0;
/*
Cerințe pentru CarteAudio:

Constructori (cel cu parametri apelează constructorul din Carte), constructor de copiere (apelează pe cel din Carte), destructor.
operator= (apelează operator= din Carte).
afisare() care apelează Carte::afisare() și adaugă câmpurile proprii.
operator<< și operator>> (cel din derivată îl apelează pe cel din bază).
operator+= care primește un int și mărește durataMinute.

Fișiere (text):

operator<< pentru fstream și operator>> pentru ifstream, la ambele clase, câte un câmp pe linie.
*/
class CarteAudio : public Carte {
private:
	int durataminute;
	char* narator;
public:
	CarteAudio() : Carte() {
		this->durataminute = 0;
		this->narator = nullptr;
	}

	CarteAudio(int id, string titlu, float pret,
		int nrCapitole, float* paginiPerCapitol, int durataminute, const char* narator) :
		Carte(id, titlu, pret, nrCapitole, paginiPerCapitol) {
		this->durataminute = durataminute;
		if (narator != nullptr) {
			this->narator = new char[strlen(narator) + 1];
			strcpy(this->narator, narator);
		}
		else {
			this->narator = nullptr;
		}
	}

	CarteAudio(const CarteAudio& c) : Carte(c) {
		this->durataminute = c.durataminute;
		if (c.narator != nullptr) {
			this->narator = new char[strlen(c.narator) + 1];
			strcpy(this->narator, c.narator);
		}
		else this->narator = nullptr;
	}

	~CarteAudio() {
		if (this->narator != nullptr) delete[] this->narator;
	}

	void operator=(const CarteAudio& c) {
		this->Carte::operator=(c);
		this->durataminute = c.durataminute;
		if (this->narator != nullptr) {
			delete[] this->narator;
			this->narator = nullptr;
		}
		if (c.narator != nullptr) {
			this->narator = new char[strlen(c.narator) + 1];
			strcpy(this->narator, c.narator);
		}
		else this->narator = nullptr;
	}

	void afisare() {
		this->Carte::afisare();
		cout << endl << "DURATA MINUTE: " << this->durataminute;
		if (this->narator != nullptr) {
			cout << endl << this->narator;
		}
	}

	void operator+=(int marire) {
		this->durataminute += marire;
	}

	friend void operator<<(ostream& out, CarteAudio c) {
		out << (Carte)c;
		out << endl << "Durata (minute): " << c.durataminute;
		if (c.narator != nullptr)
			out << "NARATOR: " << c.narator;
		else out << "NECUNOSCUT";

	}
	friend void operator>>(istream& in, CarteAudio& c) {
		in >> (Carte&)c;
		cout << "DURATAMINUTE: ";
		in >> c.durataminute;
		if (c.narator != nullptr) {
			delete[] c.narator;
			c.narator = nullptr;
		}
		cout << "narator: ";
		char buffer[30];
		in >> buffer;
		c.narator = new char[strlen(buffer) + 1];
		strcpy(c.narator, buffer);
	}

	friend void operator>>(ifstream& inFILE, CarteAudio& c) {
		inFILE >> (Carte&)c;
		cout << "DURATAMINUTE: ";
		inFILE >> c.durataminute;
		if (c.narator != nullptr) {
			delete[] c.narator;
			c.narator = nullptr;
		}
		cout << "narator: ";
		char buffer[30];
		inFILE >> buffer;
		c.narator = new char[strlen(buffer) + 1];
		strcpy(c.narator, buffer);
	}

	friend void operator<<(fstream& outFILE, CarteAudio c) {
		outFILE << (Carte)c;
		outFILE << endl << c.durataminute;
		if (c.narator != nullptr)
			outFILE  << c.narator<< endl;
		else outFILE << "NECUNOSCUT";
	}
};
int main() {
	float* pagini = new float[3]  { 30, 49 ,50 }; 
	Carte c1(1, "ION", 50, 3, pagini);
	c1.afisare();
	c1 += 20;
	cout << c1;
	if (!c1) {
		cout << endl << "pret pozitiv";
	}
	else cout << "pret neg";
	pagini = new float[2] { 20, 44};
	CarteAudio c2(2, "DUNE", 80, 2, pagini, 300 , "ANA");
	c2.afisare();
	if (c1 < c2) { cout << "c1 mai putine cap"; }
	else cout << "c2";
	Carte c3 = c1++;
	cout << "C3";
	cout << c3;
	cout << c1;
	Carte c4 = ++c1;
	cout << c4;
	cout << c1;
	
	c1[0] = 25;
	cout <<endl<<"APEL OP INDEX: "<< c1[0];

	CarteAudio ca2 = c2;
	cout << ca2;

	CarteAudio ca3;
	ca3 = c2;
	ca3 += 20;
	cout << ca3;

	pagini = new float[1] {200};
	CarteAudio ca4(3, "Emma", 60, 1, pagini, 450, "Maria");
	fstream fileStream("audio.txt", ios::out);
	fileStream << ca4;
	fileStream << c1;
	fileStream.close();

	CarteAudio ca5;
	CarteAudio ca6;
	ifstream inputFileStream("audio.txt", ios::in);
	inputFileStream >> ca5;
	inputFileStream >> ca6;
	inputFileStream.close();
	cout << endl << "Citite din fisier: ";
	cout << ca5;
	cout << ca6;
	cout << endl << "Am construit " << Carte::nrCarti << " carti!";
}
