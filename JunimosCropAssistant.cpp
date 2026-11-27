#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

#include "crop.h"
#include "mergeSort.h"
#include "BST.h"

using namespace std;

// Complejidad: O(n) - Recorre el vector para imprimir cada elemento en formato de tabla fija
void printCrops(const vector<Crop>& cropList) {
    if (cropList.empty()) {
        cout << "No hay cultivos para mostrar.\n";
        return;
    }
    cout << "\n--------------------------------------------------------------\n";
    cout << left << setw(15) << "Nombre" 
         << setw(12) << "Temporada" 
         << "Ganancia/dia\n";
    cout << "--------------------------------------------------------------\n";
    
    for (const Crop& c : cropList) {
        cout << left << setw(15) << c.getName() 
             << setw(12) << ("[" + c.getSeason() + "]") 
             << c.dailyCropsProfit() << " g/dia\n";
    }
    cout << "--------------------------------------------------------------\n";
}

int main() {
    ifstream file("crops.txt");

    if (!file.is_open()) {
        cout << "Hubo un error al abrir crops.txt.\n";
        return 1;
    }

    vector<Crop> crops;
    BST<string> cropTree; 
    string line;

    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string name, season, strGrow, strRegrow, strSell, strSeed;

        if (!getline(ss, name, ',') ||
            !getline(ss, season, ',') ||
            !getline(ss, strGrow, ',') ||
            !getline(ss, strRegrow, ',') ||
            !getline(ss, strSell, ',') ||
            !getline(ss, strSeed)) {
            continue; 
        }

        if (name.empty() || season.empty()) continue;

        try {
            int growDays = stoi(strGrow);
            int regrowDays = stoi(strRegrow);
            int sellPrice = stoi(strSell);
            int seedCost = stoi(strSeed);

            if (growDays <= 0 || regrowDays < 0 || sellPrice < 0 || seedCost < 0) {
                continue; 
            }

            Crop newCrop(name, season, growDays, regrowDays, sellPrice, seedCost);
            crops.push_back(newCrop);
            cropTree.add(name);
        } catch (const exception&) {
            continue; 
        }
    }

    file.close();

    if (crops.empty()) {
        cout << "No se cargaron cultivos validos desde crops.txt.\n";
        return 1;
    }

    Sorts<Crop> sorter;
    int opcion = 0;

    do {
        cout << "\n=== Junimo Crop Assistant ===\n";
        cout << "1. Ver lista de cultivos sin ordenar\n";
        cout << "2. Ver todos los cultivos ordenados por rentabilidad\n";
        cout << "3. Filtrar cultivos por temporada\n";
        cout << "4. Buscar informacion de un cultivo por nombre \n";
        cout << "5. Ver nombres de cultivos en orden alfabetico \n";
        cout << "6. Ver cultivos que vuelven a crecer (Multi-cosecha)\n";
        cout << "7. Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida.\n";
            opcion = 0;
            continue;
        }

        if (opcion == 1) {
            cout << "\n--- Lista de Cultivos (Sin Ordenar) ---";
            printCrops(crops);

        } else if (opcion == 2) {
            // Complejidad: O(n log n) por el Merge Sort
            vector<Crop> sortedCrops = sorter.mergeSort(crops);
            cout << "\n--- Todos los Cultivos (Ordenados por Ganancia Diaria) ---";
            printCrops(sortedCrops);

        } else if (opcion == 3) {
            int opcionTemp = 0;
            cout << "\nElige la temporada:\n";
            cout << "1. Spring\n";
            cout << "2. Summer\n";
            cout << "3. Fall\n";
            cout << "Opcion: ";
            cin >> opcionTemp;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida. \n";
                continue;
            }

            string selectedSeason = "";
            if (opcionTemp == 1) selectedSeason = "Spring";
            else if (opcionTemp == 2) selectedSeason = "Summer";
            else if (opcionTemp == 3) selectedSeason = "Fall";
            else {
                cout << "Opcion de temporada no valida.\n";
                continue;
            }

            vector<Crop> filteredCrops;
            for (const Crop& c : crops) {
                if (c.getSeason() == selectedSeason) {
                    filteredCrops.push_back(c);
                }
            }

            vector<Crop> sortedSeasonCrops = sorter.mergeSort(filteredCrops);
            cout << "\n--- Cultivos de " << selectedSeason << " (Ordenados por Ganancia Diaria) ---";
            printCrops(sortedSeasonCrops);

        } else if (opcion == 4) {
            string searchName;
            cout << "\nIngresa el nombre exacto del cultivo: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, searchName);

            if (searchName.empty()) {
                cout << "\n[X] El nombre del cultivo no puede estar vacio.\n";
                continue;
            }

            if (cropTree.find(searchName)) {
                cout << "\n[!] Cultivo encontrado.\n";
                for (const Crop& c : crops) {
                    if (c.getName() == searchName) {
                        cout << "--------------------------------------------\n";
                        cout << "Nombre:              " << c.getName() << "\n";
                        cout << "Temporada:           " << c.getSeason() << "\n";
                        cout << "Dias de crecimiento: " << c.getGrowDays() << " dias\n";
                        cout << "Dias de regrow:      " << c.getRegrowDays() << " dias\n";
                        cout << "Precio de venta:     " << c.getSellPrice() << " g\n";
                        cout << "Costo de semilla:    " << c.getSeedCost() << " g\n";
                        cout << "Ganancia diaria:     " << c.dailyCropsProfit() << " g/dia\n";
                        cout << "--------------------------------------------\n";
                        break;
                    }
                }
            } else {
                cout << "\n[X] El cultivo '" << searchName << "' no existe en el sistema.\n";
            }

        } else if (opcion == 5) {
            cout << "\n--- Cultivos en Orden Alfabetico ---\n";
            cropTree.printInorder();

        } else if (opcion == 6) {
            vector<Crop> regrowCrops;
            for (const Crop& c : crops) {
                if (c.canRegrow()) {
                    regrowCrops.push_back(c);
                }
            }

            vector<Crop> sortedRegrowCrops = sorter.mergeSort(regrowCrops);
            cout << "\n--- Cultivos con Multi-Cosecha (Ordenados por Ganancia) ---";
            printCrops(sortedRegrowCrops);

        } else if (opcion == 7) {
            cout << "Saliendo del asistente.\n";
        } else {
            cout << "Opcion invalida.\n";
        }

    } while (opcion != 7);

    return 0;
}