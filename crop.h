/*
 * Proyecto Junimo Crop Assistant — Clase Crop

  * María Fernanda Zetina Reyes 

 * Materia: TC1031 Programación de Estructuras de Datos y Algoritmos
 *          Fundamentales
 * 
 * En este archivo se define e implementa la clase Crop, la cual modela las
 * características económicas y tiempos de crecimiento de un cultivo, así como
 * el cálculo de su ganancia diaria neta y su criterio de comparación.
 */

#ifndef CROP_H
#define CROP_H

#include <string>

using namespace std;

/**
 * Crop modela los atributos y métricas de rentabilidad de un cultivo.
 * 
 * Almacena su nombre, temporada de siembra, días de crecimiento inicial, días
 * de rebrote, precio de venta y costo de semilla.
 * 
 * Permite calcular la ganancia neta diaria en una temporada de 28 días y
 * compararse con otros cultivos mediante el operador <.
 */

class Crop {
private:
    string name; 
    string season;
    int growDays;
    int regrowDays;
    int sellPrice;
    int seedCost;

public:
    // Constructores
    Crop();
    Crop(string name, string season, int growDays, int regrowDays, int sellPrice, int seedCost);

    // Getters
    string getName() const;
    string getSeason() const;
    int getGrowDays() const;
    int getRegrowDays() const;
    int getSellPrice() const;
    int getSeedCost() const;

    /**
     * canRegrow indica si el cultivo puede volver a dar fruto tras la primera cosecha.
     *
     * Evalúa si el atributo regrowDays es estrictamente mayor a cero.
     *
     * @param
     * @return bool true si es un cultivo multi-cosecha, false si es de cosecha única
     */

    bool canRegrow() const;

    /**
 * dailyCropsProfit calcula la ganancia neta diaria de un cultivo en una temporada de 28 días.
 *
 * Valida que growDays esté dentro del rango válido. Para cultivos
 * de cosecha única divide la ganancia neta (sellPrice - seedCost) entre growDays.
 * 
 * Para cultivos multi-cosecha calcula el total de cosechas posibles en 28 días,
 * obtiene el ingreso acumulado menos el costo inicial de la semilla y lo divide
 * entre los 28 días de la temporada.
 *
 * @param
 * @return float ganancia neta diaria en oro (g/día), o 0.0f si los días son inválidos
 */

    float dailyCropsProfit() const;

    /**
     * operator< compara dos cultivos según su rentabilidad diaria.
     *
     * Permite que algoritmos de ordenamiento como Merge Sort ordenen objetos Crop
     * de menor a mayor ganancia diaria neta.
     *
     * @param const Crop& other objeto Crop contra el cual se compara
     * @return bool true si la ganancia diaria de este cultivo es menor a la de other
     */

    bool operator<(const Crop& other) const;
};

// Constructor por defecto
Crop::Crop() : name(""), season(""), growDays(0), regrowDays(0), sellPrice(0), seedCost(0) {}

// Constructor por parámetros con validación de valores negativos
Crop::Crop(string name, string season, int growDays, int regrowDays, int sellPrice, int seedCost)
    : name(name),
      season(season),
      growDays(growDays > 0 ? growDays : 0),
      regrowDays(regrowDays > 0 ? regrowDays : 0),
      sellPrice(sellPrice >= 0 ? sellPrice : 0),
      seedCost(seedCost >= 0 ? seedCost : 0) {}

// Getters
string Crop::getName() const { return name; }
string Crop::getSeason() const { return season; }
int Crop::getGrowDays() const { return growDays; }
int Crop::getRegrowDays() const { return regrowDays; }
int Crop::getSellPrice() const { return sellPrice; }
int Crop::getSeedCost() const { return seedCost; }


bool Crop::canRegrow() const {
    return regrowDays > 0;
}

float Crop::dailyCropsProfit() const {
    if (growDays <= 0 || growDays > 28) return 0.0f;

    if (!canRegrow()) {
        float netProfit = sellPrice - seedCost;
        return netProfit / growDays;
    } else {
        int totalHarvest = 1 + ((28 - growDays) / regrowDays);
        float totalRevenue = totalHarvest * sellPrice;
        float netProfit = totalRevenue - seedCost;
        return netProfit / 28.0f;
    }
}

bool Crop::operator<(const Crop& other) const {
    return dailyCropsProfit() < other.dailyCropsProfit();
}

#endif