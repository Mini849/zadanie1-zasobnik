// Meno a priezvisko: Andrej Macko

#include <iostream>
#include <limits>

using namespace std;

class BoundedStack {
private:
    struct Node {
        int data;
        Node* nasledovny;
    };

    Node* vrchol;
    int pocet;
    int kapacita;

public:
    BoundedStack(int maximalnaKapacita) {
        vrchol = nullptr;
        pocet = 0;
        kapacita = maximalnaKapacita;
    }

    ~BoundedStack() {
        while (vrchol != nullptr) {
            Node* pomocny = vrchol;
            vrchol = vrchol->nasledovny;
            delete pomocny;
        }
    }

    void push(int hodnota) {
        if (pocet >= kapacita) {
            cout << "Stack Overflow" << endl;
            return;
        }

        Node* novy = new Node;
        novy->data = hodnota;
        novy->nasledovny = vrchol;
        vrchol = novy;
        pocet++;
    }

    void pop() {
        if (vrchol == nullptr) {
            cout << "Stack Underflow" << endl;
            return;
        }

        Node* pomocny = vrchol;
        cout << pomocny->data << endl;
        vrchol = vrchol->nasledovny;
        delete pomocny;
        pocet--;
    }

    void display() const {
        if (vrchol == nullptr) {
            cout << "Zasobnik je prazdny." << endl;
            return;
        }

        cout << "Obsah zasobnika:" << endl;
        Node* aktualny = vrchol;
        while (aktualny != nullptr) {
            cout << aktualny->data << endl;
            aktualny = aktualny->nasledovny;
        }
    }
};

// Vyprazdni chybny vstup z konzoly.
void vycistiVstup() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int nacitajKladnuKapacitu() {
    int kapacita;

    while (true) {
        cout << "Zadajte maximalnu kapacitu zasobnika: ";
        if (cin >> kapacita && kapacita > 0) {
            return kapacita;
        }

        cout << "Neplatna kapacita. Zadajte kladne cele cislo." << endl;
        vycistiVstup();
    }
}

bool nacitajCeleCislo(int& hodnota) {
    if (cin >> hodnota) {
        return true;
    }

    cout << "Neplatny vstup." << endl;
    vycistiVstup();
    return false;
}

int main() {
    int kapacita = nacitajKladnuKapacitu();
    BoundedStack zasobnik(kapacita);
    int volba;

    do {
        cout << endl;
        cout << "1 - Push" << endl;
        cout << "2 - Pop" << endl;
        cout << "3 - Display" << endl;
        cout << "0 - Koniec" << endl;
        cout << "Zadajte volbu: ";

        if (!(cin >> volba)) {
            cout << "Neplatna volba." << endl;
            vycistiVstup();
            continue;
        }

        if (volba == 1) {
            int hodnota;
            cout << "Zadajte cele cislo: ";
            if (nacitajCeleCislo(hodnota)) {
                zasobnik.push(hodnota);
            }
        } else if (volba == 2) {
            zasobnik.pop();
        } else if (volba == 3) {
            zasobnik.display();
        } else if (volba != 0) {
            cout << "Neplatna volba." << endl;
        }
    } while (volba != 0);

    return 0;
}
