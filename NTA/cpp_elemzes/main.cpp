#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <map>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

struct EVtipus {
    int sEV = -1;
    int lEV = -1;
};

int main() {
    map <string, EVtipus> eredmenyek;
    for (const fs::directory_entry& file : fs::directory_iterator(".."))
    {
        string nev = file.path().filename().string();
// Csak a log szövegfájlokat dolgozzuk fel
        if (file.path().extension() != ".txt" || !nev.contains("_size_") || nev.contains("_11pos"))
            continue;
// Dátum és mérési ID törlése a névből
        nev = nev.substr(14);
// Mérésfókusz (sEV/lEV) megállapítása
        bool large = nev.contains("_mEV") || nev.contains("_lEV");
// Mintanév kiolvasása
        string minta = nev.substr(0, nev.find("_size_"));

        for (string type: {"_sEV", "_mEV", "_lEV"}) {
            if (minta.contains(type))
                minta = minta.substr(0, minta.find(type));
        }
        ifstream input(file.path());
        string sor;
// A méreteloszlás fejlécének megkeresése
        while (getline(input, sor)) {
            if (sor.contains("Size / nm"))
                break;
        }
        int i = 0;
        double d, szaml;
// Méret adatok beolvasása, sEV/lEV tartományokra osztása
        while (getline(input, sor)) {
            istringstream s(sor);
            if (!(s >> d >> szaml))
                break;
            if (d > 1000)
                break;
            if (!large && d >= 30 && d < 200)
                i += szaml;
            if (large && d >= 200 && d <= 1000)
                i += szaml;
        }

        if (large)
            eredmenyek[minta].lEV = i;
        else
            eredmenyek[minta].sEV = i;
    }
//Kimenet
    cout << "Minta\tsEV(db)\tlEV(db) \n";
    for (const auto& [minta, r] : eredmenyek){
    cout << minta << "\t";
    if (r.sEV == -1)
        cout << "N/A";
    else
        cout << r.sEV;
    cout << "\t";
    if (r.lEV == -1)
        cout << "N/A";
    else
        cout << r.lEV;
    cout << "\n";
}
    return 0;
}
