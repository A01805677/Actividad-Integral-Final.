#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <unordered_map>
#include <utility>
#include <algorithm>
#include "Event.h"

using std::cout;
using std::string;
using std::vector;
using std::unordered_map;
using std::pair;

int main() {
    vector<event> bitacora = vectorizeCSV("DatosNuevos.csv");

    if (bitacora.empty()) {
        std::cerr << "Error: No se pudo abrir el archivo o esta vacio.\n";
        return 1;
    }
    unordered_map<string, pair<std::time_t, int>> accesos;
    for (event& e : bitacora) {
        std::time_t acceso_actual = std::mktime(&e.ts);
        string dominio = e.domain_d;
        if (accesos.count(dominio) == 0) {
            accesos[dominio] = { acceso_actual, 0 };
        }
        else {
            double diferencia = std::difftime(acceso_actual, accesos[dominio].first);
            if (diferencia <= 30.0) {
                accesos[dominio].second++;
            }
            accesos[dominio].first = acceso_actual;
        }
    }
    cout << "Conteo de accesos cercanos\n";
    for (const auto& par : accesos) {
        cout << "Dominio: " << par.first << " con " << par.second.second << " accesos cercanos.\n";
    }

    vector<pair<string, int>> ranking;
    ranking.reserve(accesos.size());

    for (const auto& par : accesos) {
        ranking.push_back({ par.first, par.second.second });
    }

    std::sort(ranking.begin(), ranking.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
        });
    cout << "\nDominios con mayor numero de accesos\n";
    int limite = std::min(10, static_cast<int>(ranking.size()));
    for (int i = 0; i < limite; ++i) {
        cout << (i + 1) << ". " << ranking[i].first << " -> " << ranking[i].second << " accesos cercanos.\n";
    }
    return 0;
}
