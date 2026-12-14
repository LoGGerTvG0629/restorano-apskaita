// Restorano mini apskaitos sistema - pusryciu uzsakymai ir saskaitos
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct menuItemType {
    string menuItem;     // patiekalo pavadinimas
    double menuPrice;    // patiekalo kaina (2 skaitmenys po kablelio)
};

const double PVM = 0.21;          // 21 % PVM
const int MAX_PORCIJU = 100;      // didziausias porciju skaicius vienam patiekalui

// ---------- Pagalbines funkcijos ----------

// Pasalina tarpus ir '\r' is eilutes pradzios ir pabaigos.
string apkarpyti(const string &s)
{
    int pr = 0;
    int pb = (int)s.length() - 1;
    while (pr <= pb && (s[pr] == ' ' || s[pr] == '\t' || s[pr] == '\r')) pr++;
    while (pb >= pr && (s[pb] == ' ' || s[pb] == '\t' || s[pb] == '\r')) pb--;
    return s.substr(pr, pb - pr + 1);
}

// Suskaiciuoja, kiek simboliu (ne baitu) yra UTF-8 tekste.
// Reikia, nes lietuviskos raides (s, e, u ir pan.) uzima po 2 baitus,
// o setw skaiciuoja baitus ir lygiavimas issikreiptu.
int simboliu_sk(const string &s)
{
    int kiek = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) kiek++;   // tesiamieji baitai (10xxxxxx) neskaiciuojami
    return kiek;
}

// Papildo teksta tarpais iki nurodyto plocio (simboliais).
string papildyti(const string &s, int plotis)
{
    int truksta = plotis - simboliu_sk(s);
    if (truksta < 0) truksta = 0;
    return s + string(truksta, ' ');
}

// Suapvalina suma iki centu.
double apvalinti(double x)
{
    return round(x * 100) / 100;
}

// Nuskaito sveikaji skaiciu is klaviaturos. Grazina false, jei ivestis baigesi.
// Jei ivesta ne skaicius, reiksme = -1 (tada ji bus atmesta kaip netinkama).
bool ivesti_skaiciu(int &reiksme)
{
    string eilute;
    if (!getline(cin, eilute)) return false;
    stringstream ss(apkarpyti(eilute));
    char liekana;
    if (!(ss >> reiksme) || (ss >> liekana))
        reiksme = -1;
    return true;
}

// ---------- getData ----------

// Nuskaito meniu is failo i vektoriu menuList.
// Kiekvienoje eiluteje: pavadinimas,kaina
// Grazina true, jei nuskaitytas bent vienas patiekalas ir visos eilutes teisingos.
bool getData(const string &failas, vector<menuItemType> &menuList)
{
    ifstream fd(failas);
    if (!fd.is_open())
    {
        cout << "KLAIDA: nepavyko atverti meniu failo \"" << failas << "\".\n";
        return false;
    }

    string eilute;
    int nr = 0;
    while (getline(fd, eilute))
    {
        nr++;
        eilute = apkarpyti(eilute);
        if (eilute.empty()) continue;            // tuscias eilutes praleidziame

        // Kaina yra po paskutinio kablelio, todel pavadinime kableliai netrukdo.
        size_t kablelis = eilute.rfind(',');
        if (kablelis == string::npos)
        {
            cout << "KLAIDA: " << nr << " meniu eiluteje nera kablelio.\n";
            return false;
        }

        menuItemType patiekalas;
        patiekalas.menuItem = apkarpyti(eilute.substr(0, kablelis));

        stringstream ss(eilute.substr(kablelis + 1));
        char liekana;
        if (patiekalas.menuItem.empty() || !(ss >> patiekalas.menuPrice) ||
            (ss >> liekana) || patiekalas.menuPrice <= 0)
        {
            cout << "KLAIDA: " << nr << " meniu eilute netinkama: \"" << eilute << "\".\n";
            return false;
        }
        menuList.push_back(patiekalas);
    }

    if (menuList.empty())
    {
        cout << "KLAIDA: meniu failas tuscias.\n";
        return false;
    }
    return true;
}

// ---------- showMenu ----------

// Isveda pusryciu meniu ir paaiskina, kaip pasirinkti patiekalus.
void showMenu(const vector<menuItemType> &menuList)
{
    cout << "Sveiki atvykę į restoraną „Saulėtas rytas“\n\n";
    cout << "PUSRYČIŲ MENIU\n";
    cout << fixed << setprecision(2);
    for (int i = 0; i < (int)menuList.size(); i++)
    {
        cout << setw(2) << i + 1 << ". " << papildyti(menuList[i].menuItem, 38)
             << setw(6) << menuList[i].menuPrice << "€\n";
    }
    cout << "\nKaip užsisakyti:\n"
         << "  įveskite patiekalo numerį (1-" << menuList.size() << "), tada porcijų skaičių.\n"
         << "  Tą patį patiekalą galima pasirinkti kelis kartus - porcijos susumuojamos.\n"
         << "  Įveskite 0, kai baigsite užsakymą.\n\n";
}

// ---------- Uzsakymo ivedimas ----------

// Leidzia pasirinkti patiekalus ir porcijas. porcijos[i] - kiek porciju uzsakyta i-ojo patiekalo.
// Neteisinga ivestis kartojama, uzsakymas tuo metu nekeiciamas.
void takeOrder(const vector<menuItemType> &menuList, vector<int> &porcijos)
{
    int n = menuList.size();
    while (true)
    {
        int nr;
        cout << "Patiekalo numeris (1-" << n << ", 0 - baigti): ";
        if (!ivesti_skaiciu(nr)) return;
        if (nr == 0) return;
        if (nr < 1 || nr > n)
        {
            cout << "Neteisingas patiekalo numeris. Leistina: nuo 1 iki " << n
                 << " arba 0 užsakymui baigti.\n";
            continue;
        }

        int kiek;
        while (true)
        {
            cout << "Porcijų skaičius patiekalui „" << menuList[nr - 1].menuItem
                 << "“ (1-" << MAX_PORCIJU << "): ";
            if (!ivesti_skaiciu(kiek)) return;
            if (kiek >= 1 && kiek <= MAX_PORCIJU) break;
            cout << "Neteisingas porcijų skaičius. Leistina: nuo 1 iki " << MAX_PORCIJU << ".\n";
        }

        if (porcijos[nr - 1] + kiek > MAX_PORCIJU)
        {
            cout << "Iš viso vieno patiekalo galima užsakyti ne daugiau kaip " << MAX_PORCIJU
                 << " porcijų. Užsakymas nepakeistas.\n";
            continue;
        }
        porcijos[nr - 1] += kiek;
        cout << "Pridėta: " << kiek << " x " << menuList[nr - 1].menuItem
             << " (iš viso " << porcijos[nr - 1] << ")\n";
    }
}

// ---------- printCheck ----------

// Apskaiciuoja tarpine suma, PVM ir galutine suma, isveda saskaita i ekrana
// ir iraso ta pacia saskaita i faila. Grazina true, jei failas irasytas.
bool printCheck(const vector<menuItemType> &menuList, const vector<int> &porcijos,
                const string &failas)
{
    // Saskaita pirmiausia suformuojama vienoje vietoje, tada ta pati
    // isvedama i ekrana ir irasoma i faila - todel jos tikrai sutampa.
    stringstream saskaita;
    saskaita << fixed << setprecision(2);
    saskaita << "Sveiki atvykę į restoraną „Saulėtas rytas“\n\n";

    double tarpine = 0;
    for (int i = 0; i < (int)menuList.size(); i++)
    {
        if (porcijos[i] == 0) continue;
        double eilutes_suma = porcijos[i] * menuList[i].menuPrice;
        tarpine += eilutes_suma;
        saskaita << left << setw(3) << porcijos[i] << right
                 << papildyti(menuList[i].menuItem, 38) << setw(6) << eilutes_suma << "€\n";
    }

    double mokesciai = apvalinti(tarpine * PVM);
    double galutine = tarpine + mokesciai;

    saskaita << "\n"
             << papildyti("Tarpinė suma", 41) << setw(6) << tarpine << "€\n"
             << papildyti("Mokesčiai (21%)", 41) << setw(6) << mokesciai << "€\n"
             << papildyti("Galutinė suma", 41) << setw(6) << galutine << "€\n";

    cout << "\n" << saskaita.str();

    ofstream fr(failas);
    if (!fr.is_open())
    {
        cout << "\nKLAIDA: nepavyko atverti failo \"" << failas << "\" rašymui.\n";
        return false;
    }
    fr << saskaita.str();
    fr.close();
    if (fr.fail())
    {
        cout << "\nKLAIDA: nepavyko įrašyti sąskaitos į failą \"" << failas << "\".\n";
        return false;
    }
    cout << "\nSąskaita išsaugota faile " << failas << "\n";
    return true;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // kad Windows konsoleje rodytusi lietuviskos raides ir €
#endif

    vector<menuItemType> menuList;
    if (!getData("menu.txt", menuList))
    {
        cout << "Programa baigiama.\n";
        return 1;
    }

    showMenu(menuList);

    vector<int> porcijos(menuList.size(), 0);   // kiekvieno patiekalo porciju skaicius
    takeOrder(menuList, porcijos);

    bool uzsakyta = false;
    for (int i = 0; i < (int)porcijos.size(); i++)
        if (porcijos[i] > 0) uzsakyta = true;

    if (!uzsakyta)
    {
        cout << "\nNepasirinktas nė vienas patiekalas - sąskaita neformuojama.\n";
        return 0;
    }

    printCheck(menuList, porcijos, "receipt.txt");
    return 0;
}
