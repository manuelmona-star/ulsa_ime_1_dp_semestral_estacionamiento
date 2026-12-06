#pragma once

// =====================================================
// MODULO 6: CARACTERISTICA UNICA
// Responsable: [nombre y matricula, o "Todo el equipo" en equipos de 5]
//
// Cada equipo implementa solo su caracteristica (seccion 2.5 de
// PROYECTO.md). Borren las guias de los demas equipos y dejen la suya.
//
// Regla: esta caracteristica no modifica los modulos 1 a 5. Se conecta
// desde main.cpp, en los puntos marcados con "CONEXION".
// Estructura obligatoria: recibe al menos un dato por apuntador.
// =====================================================

#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include "utilerias.h"
#include "estacionamiento.h"

inline std::string formatearHora(time_t hora) {
    char texto[TAM_TEXTO_HORA];
    tm* fecha = localtime(&hora);
    strftime(texto, sizeof(texto), "%H:%M:%S", fecha);
    return std::string(texto);
}


inline void registrarHoraEntrada(Cajon* cajon) {
    cajon->horaEntrada = time(nullptr);
    std::cout << "Hora de entrada: " << formatearHora(cajon->horaEntrada)
              << "\n";
}


inline void acumularEstancia(Estacionamiento& est, const Cajon* cajon,
                             double segundos) {
    if (est.salidasRegistradas == 0 || segundos > est.estanciaMasLarga) {
        est.estanciaMasLarga = segundos;
        est.loteEstanciaMasLarga = cajon->codigoLote;
    }

    est.salidasRegistradas++;
    est.totalSegundos += segundos;
}

 
inline void registrarHoraSalida(Estacionamiento& est, Cajon* cajon) {
    cajon->horaSalida = time(nullptr);
    double segundos = difftime(cajon->horaSalida, cajon->horaEntrada);

    std::cout << "Hora de entrada: " << formatearHora(cajon->horaEntrada)
              << "\n";
    std::cout << "Hora de salida: " << formatearHora(cajon->horaSalida)
              << "\n";
    std::cout << "Tiempo en el estacionamiento: "
              << static_cast<long>(segundos) << " segundos\n";

    acumularEstancia(est, cajon, segundos);
}


inline void mostrarResumenEstancias(const Estacionamiento& est) {
    std::cout << "--- RESUMEN DE ESTANCIAS ---\n";

    if (est.salidasRegistradas == 0) {
        std::cout << "No hubo salidas registradas.\n";
        return;
    }

    double promedio = est.totalSegundos / est.salidasRegistradas;

    std::cout << "Salidas registradas: " << est.salidasRegistradas << "\n";
    std::cout << "Estancia mas larga: "
              << static_cast<long>(est.estanciaMasLarga) << " segundos ("
              << est.loteEstanciaMasLarga << ")\n";

    // Conserva y restaura la precision de salida
    std::streamsize precisionAnterior = std::cout.precision();
    std::cout << "Estancia promedio: " << std::fixed << std::setprecision(1)
              << promedio << " segundos\n";
    std::cout.unsetf(std::ios::fixed);
    std::cout.precision(precisionAnterior);
}
