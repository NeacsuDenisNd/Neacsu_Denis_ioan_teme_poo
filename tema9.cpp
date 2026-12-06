#include<iostream>
using namespace std;
class Produs {
private:
    float pret = 0;
public:
    Produs() {}

    Produs(float pret) {
        this->pret = pret;
    }
    float getPret() {
        return this->pret;
    }
};

class Comanda {
private:
    Produs* produse;
    int nrProduse;
    string client;

public:
    Comanda(int nrP, string nume,
        float* preturi) {
        this->nrProduse = nrP;
        this->client = nume;
        this->produse = new Produs[nrP];
        for (int i = 0; i < nrP; i++) {
            this->produse[i] = Produs(preturi[i]);
        }
    }
    Produs& operator[](int index) {
        if (index >= 0 && index < this->nrProduse) {
            return this->produse[index];
        }
        else {
            throw "Index-ul este in afara intervalului!";
        }
    }
    string getClient() {
        return this->client;
    }
    Comanda(const Comanda& c) {
        this->nrProduse = c.nrProduse;
        this->client = c.client;

        if (c.produse != nullptr) {
            this->produse = new Produs[c.nrProduse];

            for (int i = 0; i < c.nrProduse; i++) {
                this->produse[i] = c.produse[i];
            }
        }
        else {
            this->produse = nullptr;
        }
    }
    ~Comanda() {
        if (this->produse != nullptr) {
            delete[] this->produse;
        }
    }
};

int main() {

    float* preturi = new float[3] {120, 250, 400};
    Comanda c1(3, "Andrei", preturi);
    cout << endl << "Pretul primului produs comandat de "
        << c1.getClient() << " este de "
        << c1[0].getPret() << " lei.";
    delete[] preturi;
    Comanda c2 = c1;
    cout << endl << "Pretul celui de-al doilea produs comandat de "
        << c2.getClient() << " este de "
        << c2[1].getPret() << " lei.";
    return 0;
}
