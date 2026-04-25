#include <iostream>
#include <string>
#include <list>
#include <algorithm>
#include <fstream>
#include <stdexcept>

using namespace std;

bool cnpValid(const string& cnp)
{
    if (cnp.length() != 13)
        return false;
    return all_of(cnp.begin(), cnp.end(), ::isdigit);
}

class Om
{
protected:
    string cnp;
    string adresa;
    int tel;

public:
    string nume;

    Om(string n = "", string c = "", string a = "", int t = 0)
        : nume(n), cnp(c), adresa(a), tel(t) {
    }

    virtual ~Om() {}

    virtual void citireTastatura()
    {
        cout << "Nume: ";
        getline(cin, nume);

        while (true)
        {
            cout << "CNP: ";
            getline(cin, cnp);
            try
            {
                if (!cnpValid(cnp))
                    throw runtime_error("");
                break;
            }
            catch (...)
            {
            }
        }

        cout << "Adresa: ";
        getline(cin, adresa);

        cout << "Numar de telefon: ";
        cin >> tel;
        cin.ignore();
    }

    virtual void citireFisier(istream& in)
    {
        in >> nume >> cnp >> adresa >> tel;
        in.ignore();
    }

    virtual void afiseaza(ostream& out) const
    {
        out << "Nume: " << nume << endl;
        out << "CNP: " << cnp << endl;
        out << "Adresa: " << adresa << endl;
        out << "Telefon: " << tel << endl;
    }
};

ostream& operator<<(ostream& out, const Om& o)
{
    o.afiseaza(out);
    return out;
}

class Angajat : public Om
{
private:
    int salariu;
    string post;
    string firma;

public:
    Angajat(string n = "", string c = "", string a = "", int t = 0,
        int s = 0, string p = "", string f = "")
        : Om(n, c, a, t), salariu(s), post(p), firma(f) {
    }

    void citireTastatura() override
    {
        Om::citireTastatura();

        while (true)
        {
            cout << "Salariu: ";
            cin >> salariu;
            try
            {
                if (salariu < 0)
                    throw runtime_error("");
                break;
            }
            catch (...)
            {
            }
        }
        cin.ignore();

        cout << "Post: ";
        getline(cin, post);

        cout << "Firma: ";
        getline(cin, firma);
    }

    void citireFisier(istream& in) override
    {
        Om::citireFisier(in);
        in >> salariu >> post >> firma;
        in.ignore();
    }

    void afiseaza(ostream& out) const override
    {
        Om::afiseaza(out);
        out << "Salariu: " << salariu << endl;
        out << "Post: " << post << endl;
        out << "Firma: " << firma << endl;
    }
};

class Student : public Om
{
private:
    string universitate;
    string facultate;
    string grupa;

public:
    Student(string n = "", string c = "", string a = "", int t = 0,
        string u = "", string f = "", string g = "")
        : Om(n, c, a, t), universitate(u), facultate(f), grupa(g) {
    }

    void citireTastatura() override
    {
        Om::citireTastatura();

        cout << "Universitate: ";
        getline(cin, universitate);

        cout << "Facultate: ";
        getline(cin, facultate);

        cout << "Grupa: ";
        getline(cin, grupa);
    }

    void citireFisier(istream& in) override
    {
        Om::citireFisier(in);
        in >> universitate >> facultate >> grupa;
        in.ignore();
    }

    void afiseaza(ostream& out) const override
    {
        Om::afiseaza(out);
        out << "Universitate: " << universitate << endl;
        out << "Facultate: " << facultate << endl;
        out << "Grupa: " << grupa << endl;
    }
};

class Oameni
{
private:
    list<Om*> oameni;

public:
    ~Oameni()
    {
        for (auto p : oameni)
            delete p;
    }

    void adaugareTastatura()
    {
        string tip;
        cout << "Tipul persoanei (angajat/student): ";
        getline(cin, tip);

        if (tip == "angajat")
        {
            Om* p = new Angajat;
            p->citireTastatura();
            oameni.push_back(p);
        }
        else if (tip == "student")
        {
            Om* p = new Student;
            p->citireTastatura();
            oameni.push_back(p);
        }
    }

    void adaugareFisier(const string& numeFisier)
    {
        ifstream fin(numeFisier);
        if (!fin)
            return;

        string tip;
        while (fin >> tip)
        {
            if (tip == "angajat")
            {
                Om* p = new Angajat;
                p->citireFisier(fin);
                oameni.push_back(p);
            }
            else if (tip == "student")
            {
                Om* p = new Student;
                p->citireFisier(fin);
                oameni.push_back(p);
            }
        }
        fin.close();
    }

    void afisareEcran() const
    {
        for (auto p : oameni)
        {
            p->afiseaza(cout);
            cout << endl;
        }
    }

    void afisareFisier(const string& numeFisier) const
    {
        ofstream fout(numeFisier);
        if (!fout)
            return;

        for (auto p : oameni)
        {
            p->afiseaza(fout);
            fout << endl;
        }
        fout.close();
    }

    void cautare()
    {
        string n;
        cout << "Nume cautat: ";
        getline(cin, n);

        for (auto p : oameni)
            if (p->nume == n)
            {
                p->afiseaza(cout);
                return;
            }
    }

    static bool alfabetic(Om* a, Om* b)
    {
        return a->nume < b->nume;
    }

    void sortare()
    {
        oameni.sort(alfabetic);
    }

    void stergere()
    {
        string n;
        cout << "Nume de sters: ";
        getline(cin, n);

        for (auto it = oameni.begin(); it != oameni.end(); ++it)
        {
            if ((*it)->nume == n)
            {
                delete* it;
                oameni.erase(it);
                return;
            }
        }
    }
};

int main()
{
    Oameni lista;
    int opt;
    string fisier;

    do
    {
        cout << "1. Adaugare tastatura\n";
        cout << "2. Adaugare fisier\n";
        cout << "3. Afisare ecran\n";
        cout << "4. Afisare fisier\n";
        cout << "5. Cautare\n";
        cout << "6. Sortare\n";
        cout << "7. Stergere\n";
        cout << "0. Iesire\n";
        cout << "Optiune: ";

        cin >> opt;
        cin.ignore();

        switch (opt)
        {
        case 1: lista.adaugareTastatura(); break;
        case 2:
            cout << "Nume fisier: ";
            getline(cin, fisier);
            lista.adaugareFisier(fisier);
            break;
        case 3: lista.afisareEcran(); break;
        case 4:
            cout << "Nume fisier: ";
            getline(cin, fisier);
            lista.afisareFisier(fisier);
            break;
        case 5: lista.cautare(); break;
        case 6: lista.sortare(); lista.afisareEcran(); break;
        case 7: lista.stergere(); break;
        case 0: return 0;
        }
    } while (true);
    return 0;
}
