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
const int MAX_CAJONES = 3;
const int DIGITOS_LOTE = 2;
const int TAM_TEXTO_HORA = 9;
// Tamaño máximo del texto de una hora: "HH:MM:SS" más el carácter final.
struct TipoVehiculo {
    std::string nombre;
    int capacidad = 0;
};

struct Cajon {
    bool ocupado = false;
    std::string codigoLote;
    std::time_t horaEntrada = 0; // Hora en la que entro el vehiculo.
    std::time_t horaSalida = 0; // Hora en que salio el vehiculo.
};

struct Estacionamiento {
    TipoVehiculo tipos[NUM_TIPOS];          // Catalogo de tipos
    Cajon cajones[NUM_TIPOS][MAX_CAJONES];  // Fila: tipo. Columna: cajon - 1

   // Datos acumulados por la característica única del módulo 6.
    int salidasRegistradas = 0;          // Las salidas registradas
    double totalSegundos = 0.0;          // Suma de estancias, para el promedio
    double estanciaMasLarga = 0.0;       // La estancia mas larga...
    std::string loteEstanciaMasLarga;    // y el lote donde ocurrio
};

// Esta tabla define el nombre y la capacidad de cada fila de cajones.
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