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

// Formatea una hora (time_t) como texto HH:MM:SS en hora local.
inline std::string formatearHora(time_t hora) {
    char texto[TAM_TEXTO_HORA];
    tm* fecha = localtime(&hora);
    strftime(texto, sizeof(texto), "%H:%M:%S", fecha);
    return std::string(texto);
}

// CONEXION 1: tras aceptar una entrada, guarda y muestra su hora.
// Recibe un apuntador al cajon ocupado.
inline void registrarHoraEntrada(Cajon* cajon) {
    cajon->horaEntrada = time(nullptr);
    std::cout << "Hora de entrada: " << formatearHora(cajon->horaEntrada)
              << "\n";
}

// Acumula una estancia; en empates conserva la primera estancia mas larga.
// Recibe el estacionamiento, el cajon y la duracion en segundos.
inline void acumularEstancia(Estacionamiento& est, const Cajon* cajon,
                             double segundos) {
    if (est.salidasRegistradas == 0 || segundos > est.estanciaMasLarga) {
        est.estanciaMasLarga = segundos;
        est.loteEstanciaMasLarga = cajon->codigoLote;
    }

    est.salidasRegistradas++;
    est.totalSegundos += segundos;
}

// CONEXION 2: tras aceptar una salida, muestra las horas y la duracion,
// y acumula la estancia. El modulo 3 conserva la hora de entrada.
// Recibe el estacionamiento y un apuntador al cajon liberado.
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

// CONEXION 3: al salir, muestra el resumen y evita dividir entre cero
// cuando no hay salidas. Solo consulta el estacionamiento.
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

    // Conserva y restaura la precision de salida.
    std::streamsize precisionAnterior = std::cout.precision();
    std::cout << "Estancia promedio: " << std::fixed << std::setprecision(1)
              << promedio << " segundos\n";
    std::cout.unsetf(std::ios::fixed);
    std::cout.precision(precisionAnterior);
}

// ---------- Equipo 5: reporte de ocupacion ----------
//
// 1. ¿Que recorre el ciclo de afuera y que el de adentro?
// 2. ¿Como sabes el codigo de un lote ocupado? ¿Que modulo ya lo arma?
// 3. ¿Cuenta los ocupados recorriendo la matriz o lo guardas en algun
//    registro? ¿Que ventajas tiene cada opcion?
// 4. Si divides dos int, C++ descarta los decimales: 1 / 2 da 0.
//    ¿Como calculas el porcentaje?
// 5. ¿Que muestra el reporte si no hay vehiculos?

// ---------- Escriban aqui sus funciones ----------
