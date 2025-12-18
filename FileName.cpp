#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include<string>
using namespace std;

class Ingredient
{
private:
	const int cod;
	string denumire;
	int stoc;
	bool esteAlergen;
public:
	Ingredient():cod(0)
	{
		this->denumire="pauza";
		this->stoc = 0;
		this->esteAlergen = 1;

	}

	Ingredient(int cod, string denumire, int stoc, bool esteAlergen) : cod(cod)
	{
		this->denumire = denumire;
		this->stoc = stoc;
		this->esteAlergen = esteAlergen;
	}

	Ingredient (const Ingredient& i) : cod(i.cod)
	{
		this->denumire = i.denumire;
		this->stoc = i.stoc;
		this->esteAlergen = i.esteAlergen;
	}

	Ingredient& operator=(const Ingredient& i)
	{
		if (this != &i)
		{
			this->denumire = i.denumire;
			this->stoc = i.stoc;
			this->esteAlergen = i.esteAlergen;
		}
		return *this;
	}

	Ingredient operator-(int val) {
		Ingredient copie = *this;
		copie.stoc -= val;
		return copie;
	}

	friend Ingredient operator+(int val, const Ingredient& i)
	{
		Ingredient copy = i;
		copy.stoc += val;
		return copy;
	}

	friend ostream& operator<<(ostream& out, const Ingredient& i) {
		out << "ID: " << i.cod << " | Nume: " << i.denumire << " | Stoc: " << i.stoc << " | Alergen: " << i.esteAlergen << endl;
		return out;
	}

	string getDenumire() const
	{
		return denumire;
	}
};

class Reteta
{
private:
	string nume;
	Ingredient** ingrediente;
	int nrIngrediente;
public:
	Reteta()
	{
		nume = "n/a";
		ingrediente = nullptr;
		nrIngrediente = 0;
	}

	Reteta(string nume, Ingredient** ingrediente, int nrIngrediente)
	{
		this->nume = nume;
		this->nrIngrediente = nrIngrediente;
		if (ingrediente!=nullptr && nrIngrediente>0)
		{

			this->ingrediente = new Ingredient * [nrIngrediente];
			for (int i = 0; i < nrIngrediente; i++)
			{
				this->ingrediente[i] = new Ingredient(*ingrediente[i]);
			}
		}
		else
		{
			this->nume = nullptr;
			this->nrIngrediente = 0;
		}

	}

	void adaugaIngredient(const Ingredient& nou)
	{
		for (int i = 0; i < nrIngrediente; i++)
		{
			if (ingrediente[i]->getDenumire() == nou.getDenumire())
			{
				cout << "\nIngredientul '" << nou.getDenumire() << "' exista deja.";
				return;
			}
		}

		Ingredient** temp = new Ingredient * [nrIngrediente + 1];
		for (int i = 0; i < nrIngrediente; i++) {
			temp[i] = ingrediente[i];
		}
		temp[nrIngrediente] = new Ingredient(nou);
		delete[] ingrediente;
		ingrediente = temp;
		nrIngrediente++;
	}

	void afisareReteta() const {
		cout << "\n--- Continut Reteta (Gestionat prin Pointer de Pointeri) ---" << endl;
		for (int i = 0; i < nrIngrediente; i++) {
			cout << *ingrediente[i] << endl;
		}
	}

	~Reteta() {
		for (int i = 0; i < nrIngrediente; i++) {
			delete ingrediente[i];
		}
		delete[] ingrediente;
	}

};

int main()
{
	Ingredient i1(102, "Faina", 100, false);
	Ingredient i2;
	cout << i1;
	i1 = i2;
	i2 = i1 - 10;
	i1 = 10 + i2;
	cout << i1;

	cout << endl << endl;

	Ingredient i3(101, "Faina", 100, true);
	Ingredient i4(102, "Ou", 10, true);

	Reteta r;
	r.adaugaIngredient(i1);
	r.adaugaIngredient(i2);
	r.adaugaIngredient(i1); //unicitate

	r.afisareReteta();
}