#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <unordered_map>
#include <utility>
#include "Event.h"

using std::cout;
using std::string;
using std::vector;
using std::unordered_map;
using std::pair;

int main() {
    vector<event> bitacora = vectorizeCSV("DatosNuevos.csv");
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
    string objetivo = "";
    int max_cercanos = -1;

    for (const auto& par : accesos) {
        cout << " - Dominio: " << par.first << " con " << par.second.second << " accesos cercanos. "<< "\n";

        if (par.second.second > max_cercanos) {
            max_cercanos = par.second.second;
            objetivo = par.first;
        }
    }

    cout << "\nPosible objetivo de DDoS: " << objetivo << " con " << max_cercanos << " accesos cercanos.\n";

    return 0;
}