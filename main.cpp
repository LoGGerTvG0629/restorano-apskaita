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

    cout << "Nuskaityta patiekalu: " << menuList.size() << "\n";
    for (int i = 0; i < (int)menuList.size(); i++)
        cout << menuList[i].menuItem << " - " << menuList[i].menuPrice << "\n";
    return 0;
}
