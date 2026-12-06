#pragma once

// =====================================================
// BASE COMUN DEL PROYECTO (bloque 0, de todo el equipo)
//
// Este archivo trae las constantes, el catalogo inicial y los
// registros (struct) del estacionamiento.
//
// Los registros estan INCOMPLETOS A PROPOSITO. Lean las pistas y
// agreguen los datos que les falten para resolver sus modulos y
// su caracteristica unica.
//
// Debajo de los registros, el equipo escribe las funciones que
// varios modulos necesiten.
// =====================================================

#include <string>
#include <ctime>
const int NUM_TIPOS = 3;

// Cantidad maxima de cajones que puede tener una zona.
// Es la cantidad de columnas de la matriz de cajones.
// Ninguna capacidad del catalogo puede ser mayor que este valor.
const int MAX_CAJONES = 3;
const int DIGITOS_LOTE = 2;
//Tamano del texto de una hora "HH:MM:SS": 8 caracteres mas el fin de
// texto. Lo usa la caracteristica unica (tiempo de estancia).
const int TAM_TEXTO_HORA = 9;
// ---------- Registros (equipo) ----------

// Un tipo de vehiculo del catalogo, con la capacidad de su zona.
struct TipoVehiculo {
    std::string nombre;
    int capacidad = 0;

    // PISTA: ¿un tipo de vehiculo tiene otros datos fijos que el programa
    //        necesite conocer? Por ejemplo, ¿cuanto se cobra por el?
};

// Un cajon de la matriz del estacionamiento.
struct Cajon {
    bool ocupado = false;
    std::string codigoLote;
    std::time_t horaEntrada = 0; // Hora en la que entro el vehiculo.
    std::time_t horaSalida = 0; // Hora en que salio el vehiculo.
};

// Todos los datos del programa. Se declara una sola variable de este
// tipo en main y se pasa por referencia a cada modulo.
struct Estacionamiento {
    TipoVehiculo tipos[NUM_TIPOS];          // Catalogo de tipos
    Cajon cajones[NUM_TIPOS][MAX_CAJONES];  // Fila: tipo. Columna: cajon - 1

   // Datos durante la ejecucion
    int salidasRegistradas = 0;          // Las salidas registradas
    double totalSegundos = 0.0;          // Suma de estancias, para el promedio
    double estanciaMasLarga = 0.0;       // La estancia mas larga...
    std::string loteEstanciaMasLarga;    // y el lote donde ocurrio
};

// ---------- Catalogo inicial ----------
// Los tipos de vehiculo con los que arranca el programa, en el orden
// de las filas de la matriz.
//
// PISTA (equipos 1 y 2): para ampliar el programa, ¿que lineas de este
//        archivo tendrian que cambiar? Si tuvieran que cambiar algo en
//        un modulo, el programa no esta bien generalizado.
const TipoVehiculo CATALOGO_INICIAL[NUM_TIPOS] = {
    {"SUV", 2},
    {"SEDAN", 2},
    {"COMPACTO", 3}
};

// ---------- Funciones comunes (equipo) ----------
// Escriban aqui las funciones que varios modulos comparten.

// std::string aMayusculas(const std::string& texto);
// TipoVehiculo* buscarTipo(Estacionamiento& est, const std::string& nombre);
// int obtenerFila(const Estacionamiento& est, const TipoVehiculo* tipo);
// std::string generarCodigoLote(const Estacionamiento& est, int fila, int columna);
// Cajon* buscarCajonPorCodigo(Estacionamiento& est, const std::string& codigo);
```