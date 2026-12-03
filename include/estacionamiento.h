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

// ---------- Constantes compartidas ----------
// Una constante no es una variable global: su valor nunca cambia.

// Cantidad de tipos de vehiculo del catalogo.
// Tambien es la cantidad de filas de la matriz de cajones.
const int NUM_TIPOS = 3;

// Cantidad maxima de cajones que puede tener una zona.
// Es la cantidad de columnas de la matriz de cajones.
// Ninguna capacidad del catalogo puede ser mayor que este valor.
const int MAX_CAJONES = 3;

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
};

    // PISTA: mientras un vehiculo esta dentro, ¿que necesitas recordar de el?
    // PISTA: si una funcion recibe un apuntador a un Cajon, ¿como sabra
    //        cual es su codigo de lote (por ejemplo, "SUV-01")?
};

// Todos los datos del programa. Se declara una sola variable de este
// tipo en main y se pasa por referencia a cada modulo.
struct Estacionamiento {
    TipoVehiculo tipos[NUM_TIPOS];          // Catalogo de tipos
    Cajon cajones[NUM_TIPOS][MAX_CAJONES];  // Fila: tipo. Columna: cajon - 1

    // PISTA: ¿hay datos que pertenecen a todo el estacionamiento y no a un
    //        solo cajon? Por ejemplo, un numero que avanza con cada ticket,
    //        o datos que se acumulan durante toda la ejecucion.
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
