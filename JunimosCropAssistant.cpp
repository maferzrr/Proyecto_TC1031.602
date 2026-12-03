/*
 * Proyecto Junimo Crop Assistant — Programa Principal

  * María Fernanda Zetina Reyes

 * Materia: TC1031 Programación de Estructuras de Datos y Algoritmos
 *          Fundamentales
 * 
 * En este archivo se implementa la interfaz de consola del asistente, la
 * lectura y validación de datos desde crops.txt, el llenado del vector y
 * del Árbol Binario de Búsqueda (BST), el ordenamiento con Merge Sort y la
 * exportación de reportes a archivos de texto.
 */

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

/**
 * printCrops despliega en consola una tabla formateada con los cultivos recibidos.
 *
 * Verifica si el vector está vacío y recorre la lista mostrando el nombre, la temporada entre
 * corchetes y la ganancia diaria neta de cada cultivo.
 *
 * @param const vector<Crop>& cropList referencia constante al vector de cultivos a imprimir
 * @return
 */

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

/**
 * exportFile  guarda en un archivo de texto una tabla con los cultivos recibidos.
 *
 * Valida que el vector no esté vacío, abre un flujo de salida (ofstream) hacia
 * fileName, escribe la tabla formateada con nombre, temporada y ganancia
 * diaria, y cierra el archivo al terminar.
 *
 * @param const vector<Crop>& cropList vector de cultivos a exportar,
 *        const string& fileName nombre del archivo de salida (.txt)
 * @return
 */

void exportFile (const vector<Crop>& cropList, const string& fileName) {
    if (cropList.empty()) {
        cout << "\n[!] No hay datos para exportar.\n";
        return;
    }

    ofstream outFile(fileName);

    if (!outFile.is_open()) {
        cout << "\n[X] Error: No se pudo generar el reporte en la carpeta.\n";
        return;
    }

    cout << "\n[*] Generando registro en " << fileName << endl;

    outFile << "--------------------------------------------------------------\n";
    outFile << left << setw(15) << "Nombre" 
            << setw(12) << "Temporada" 
            << "Ganancia/dia\n";
    outFile << "--------------------------------------------------------------\n";
    
    for (const Crop& c : cropList) {
        outFile << left << setw(15) << c.getName() 
                << setw(12) << ("[" + c.getSeason() + "]") 
                << c.dailyCropsProfit() << " g/dia\n";
    }
    outFile << "--------------------------------------------------------------\n";
    outFile << "Reporte generado por Junimo Crop Assistant. \n";

    outFile.close();
    cout << "Reporte exportado exitosamente.\n";
}

/**
 * main punto de entrada del sistema Junimo Crop Assistant.
 *
 * Lee y valida los registros de cultivos desde el archivo crops.txt, pobla
 * tanto el vector principal como el Árbol Binario de Búsqueda (BST) de nombres,
 * y ejecuta un menú interactivo en consola para consultar, filtrar, ordenar y
 * exportar reportes de rentabilidad.
 *
 * @param
 * @return int 0 si finaliza correctamente, 1 si ocurre un error al cargar los datos
 */

int main() {
    ifstream file("crops.txt");

    if (!file.is_open()) {
        cout << "Hubo un error al abrir crops.txt.\n";
        return 1;
    }

    vector<Crop> crops;
    BST<string> cropTree;
    string line;

    // Descarta los encabezados del archivo
    getline(file, line);


    // Lectura del archivo linea por linea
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


        // Convierte las cadenas numéricas a enteros
        try {
            int growDays = stoi(strGrow);
            int regrowDays = stoi(strRegrow);
            int sellPrice = stoi(strSell);
            int seedCost = stoi(strSeed);

            if (growDays <= 0 || regrowDays < 0 || sellPrice < 0 || seedCost < 0) {
                continue;
            }
            
            // Crea el objeto Crop y lo guarda tanto en el vector como en el BST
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
        cout << "7. Guardar reporte de rentabilidad actual (en archivo)\n"; 
        cout << "8. Salir\n";                                            
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Por favor ingresa un numero.\n";
            opcion = 0;
            continue;
        }

        if (opcion == 1) {
            cout << "\n--- Lista de Cultivos (Sin Ordenar) ---";
            printCrops(crops);

        } else if (opcion == 2) {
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
                cout << "Entrada invalida. Debes ingresar 1, 2 o 3.\n";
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
            cout << "\n--- Cultivos en Orden Alfabetico (BST Inorder) ---\n";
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

        } 
        else if (opcion == 7) {
            int subOpcion = 0;
            cout << "\n¿Que lista deseas guardar en el reporte?\n";
            cout << "1. Lista completa (sin ordenar)\n";
            cout << "2. Lista completa (ordenada por ganancia)\n";
            cout << "3. Lista de cultivos multi-cosecha (ordenada)\n";
            cout << "Opcion: ";
            cin >> subOpcion;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida.\n";
                continue;
            }

            if (subOpcion == 1) {
             exportFile (crops, "Junimo_Reporte_Completo.txt");
            } else if (subOpcion == 2) {
                vector<Crop> sortedCrops = sorter.mergeSort(crops);
             exportFile (sortedCrops, "Junimo_Reporte_Rentabilidad.txt");
            } else if (subOpcion == 3) {
                 vector<Crop> regrowCrops;
                for (const Crop& c : crops) {
                    if (c.canRegrow()) regrowCrops.push_back(c);
                }
                vector<Crop> sortedRegrowCrops = sorter.mergeSort(regrowCrops);
             exportFile (sortedRegrowCrops, "Junimo_Reporte_MultiCosecha.txt");
            } else {
                cout << "Opcion no valida.\n";
            }
        }
        else if (opcion == 8) {
            cout << "Saliendo del asistente.\n";
        } else {
            cout << "Opcion invalida.\n";
        }

    } while (opcion != 8); 

    return 0;
}