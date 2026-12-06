# Proyecto Semestral: Simulador de Acceso a Estacionamiento

> **Importante:** este README es del equipo y debe tener aportaciones de todos los integrantes. La guía completa está en [`PROYECTO.md`](PROYECTO.md).

## 1. Equipo

**Número de equipo:** 3  
**Característica única:** Tiempo de estancia  
**Tema académico:** Diseño de programas: pensar antes de programar

## 2. Integrantes

| Módulo | Matrícula | Nombre | Usuario de GitHub | Tema |
| --- | --- | --- | --- | --- |
| 1 | 26334 | Manuel Mona Perez | manuelmona-star | Catálogo de tipos |
| 2 | 26212 | Romeo Ramos | romeoramos-ctrl | Registro de entrada |
| 3 | 26221 | Juan Antonio Rodriguez Ziñiga | juanrodriguezz-beep | Registro de salida |
| 4 | 26083 | Luis Enrique Ruvalcaba Alvarez | LuisRuvalcaba18 | Códigos de lote |
| 5 | 26102 | Emiliano Ferrer | emilianoferrer-eng | Mapa del estacionamiento |
| 6 | 26141 | Alan Rodrigo Guardiola Martinez | AlanG2436 | Característica única |

## 3. Opciones del menú

```
1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
```

- Si se teclea un número que no está en el menú, el programa avisa que la opción no es válida y vuelve a mostrar el menú.
- Si se teclea algo que no es número, `leerEntero` vuelve a pedir la opción.
- Al elegir "Salir", antes de terminar se muestra el resumen de estancias (característica única).

## 4. Cómo compilar y ejecutar

Desde la carpeta del proyecto:

```
g++ -Wall -Wextra -std=c++17 -Iinclude src/main.cpp -o estacionamiento
```

Para ejecutar en macOS:

```
./estacionamiento
```

Para ejecutar en Windows:

```
.\estacionamiento.exe
```

## 5. Tipos de datos abstractos (TDA)

Todos los registros están en `include/estacionamiento.h`.

### `TipoVehiculo`: un tipo del catálogo

| Dato | Tipo | Para qué |
| --- | --- | --- |
| `nombre` | `string` | Nombre del tipo: `SUV`, `SEDAN` o `COMPACTO`. |
| `capacidad` | `int` | Cuántos cajones tiene la zona de ese tipo. |

**Operaciones:** `inicializarCatalogo`, `buscarTipo`, `mostrarTiposValidos` y `obtenerFila` (módulo 1).

**Por qué:** el catálogo es un arreglo de `NUM_TIPOS` registros `TipoVehiculo`. La posición de cada tipo en el arreglo es su fila en la matriz de cajones. El programa recorre el catálogo en lugar de comparar contra nombres escritos en el código, como `"SUV"`. No le agregamos datos, porque nuestra característica no necesita tarifa.

### `Cajon`: una casilla de la matriz

| Dato | Tipo | Para qué |
| --- | --- | --- |
| `ocupado` | `bool` | Si hay un vehículo en el cajón. |
| `codigoLote` | `string` | Código del lote (`SUV-01`). Se guarda al entrar, para que quien reciba un apuntador al cajón sepa su código. |
| `horaEntrada` | `time_t` | **Agregado.** Hora real en que entró el vehículo. Se conserva al salir para calcular la estancia. |
| `horaSalida` | `time_t` | **Agregado.** Hora real en que salió el vehículo. |

**Operaciones:** `buscarCajonLibre` y `ocuparCajon` (módulo 2), `liberarCajon` (módulo 3), `buscarCajonPorCodigo` (módulo 4), `registrarHoraEntrada` y `registrarHoraSalida` (módulo 6).

**Por qué:** cada casilla de la matriz es un `Cajon`. Al salir, `liberarCajon` solo cambia `ocupado` a `false`. Así el cajón conserva su código y su hora de entrada, y la característica única puede calcular el tiempo.

### `Estacionamiento`: todos los datos del programa

| Dato | Tipo | Para qué |
| --- | --- | --- |
| `tipos[NUM_TIPOS]` | arreglo de `TipoVehiculo` | El catálogo de tipos. |
| `cajones[NUM_TIPOS][MAX_CAJONES]` | matriz de `Cajon` | Fila: posición del tipo en el catálogo. Columna: número de cajón menos 1. |
| `salidasRegistradas` | `int` | **Agregado.** Cuántas salidas hubo. |
| `totalSegundos` | `double` | **Agregado.** Suma de todas las estancias, para el promedio. |
| `estanciaMasLarga` | `double` | **Agregado.** La estancia más larga, en segundos. |
| `loteEstanciaMasLarga` | `string` | **Agregado.** El lote donde ocurrió la estancia más larga. |

**Operaciones:** se declara una sola variable de este tipo en `main` y se pasa **por referencia** a todos los módulos. Se pasa **por referencia constante** a las funciones que solo lo leen: `mostrarMapa`, `mostrarResumenEstancias` y `catalogoEsValido`.

**Por qué:** así no hay variables globales. Los acumuladores de la característica van aquí porque pertenecen a toda la ejecución y no a un solo cajón.

### Constantes

| Constante | Valor | Para qué |
| --- | --- | --- |
| `NUM_TIPOS` | 3 | Tipos del catálogo y filas de la matriz. |
| `MAX_CAJONES` | 3 | Columnas de la matriz; ninguna capacidad puede ser mayor. |
| `DIGITOS_LOTE` | 2 | **Agregada.** Dígitos del número en el código del lote (`01`). |
| `TAM_TEXTO_HORA` | 9 | **Agregada.** Tamaño del texto `HH:MM:SS` más el fin de texto. |
| `CATALOGO_INICIAL` | SUV 2, SEDAN 2, COMPACTO 3 | Catálogo con el que arranca el programa. |

## 6. Funciones compartidas

| Función | Archivo | Recibe | Devuelve | La usan |
| --- | --- | --- | --- | --- |
| `leerEntero`, `leerCadena`, `aMayusculas` | `utilerias.h` | Mensaje o texto | `int` o `string` | `main.cpp` y módulos 1 a 4 |
| `buscarTipo` | `catalogo.h` (módulo 1) | `Estacionamiento&`, nombre (`const string&`) | `TipoVehiculo*`, o `nullptr` si no existe | Módulos 2 y 4 |
| `mostrarTiposValidos` | `catalogo.h` (módulo 1) | `const Estacionamiento&` | Nada (imprime) | Módulo 2 |
| `obtenerFila` | `catalogo.h` (módulo 1) | `const Estacionamiento&`, `const TipoVehiculo*` | `int`: la fila del tipo en la matriz | Módulos 2 y 4 |
| `generarCodigoLote` | `codigos_lote.h` (módulo 4) | `const Estacionamiento&`, fila y columna (por valor) | `string`, por ejemplo `"SUV-01"` | Módulo 2 |
| `buscarCajonPorCodigo` | `codigos_lote.h` (módulo 4) | `Estacionamiento&`, código (`const string&`) | `Cajon*`, o `nullptr` si el código no es válido o el lote no existe | Módulo 3 |
| `registrarEntrada` | `entrada.h` (módulo 2) | `Estacionamiento&` | `Cajon*` ocupado, o `nullptr` si se rechazó | `main.cpp` (conexión 1) |
| `registrarSalida` | `salida.h` (módulo 3) | `Estacionamiento&` | `Cajon*` liberado, o `nullptr` si se rechazó | `main.cpp` (conexión 2) |

## 7. Característica única

**¿Qué hace su característica y cómo se usa en el programa?**

Mide cuánto tiempo está cada vehículo dentro del estacionamiento:

- Al registrar una entrada, guarda la hora real de la computadora en el cajón y la muestra (`Hora de entrada: HH:MM:SS`).
- Al registrar una salida, muestra la hora de entrada, la hora de salida y los segundos que el vehículo estuvo dentro.
- Al elegir "Salir", imprime el resumen de estancias: cuántas salidas hubo, la estancia más larga con su lote y la estancia promedio con un decimal. Si dos estancias empatan como la más larga, se muestra la primera. Si no hubo salidas, lo indica.

No necesita opciones nuevas en el menú: funciona sola al registrar entradas, salidas y al salir.

**¿En qué archivos está su código y en qué punto de conexión de `main.cpp` se llama?**

El código está en `include/caracteristica.h`:

| Función | Qué hace |
| --- | --- |
| `formatearHora` | Convierte un `time_t` en texto `HH:MM:SS` con `localtime` y `strftime`. |
| `registrarHoraEntrada` | Guarda y muestra la hora de entrada. |
| `acumularEstancia` | Suma la estancia a los datos acumulados y revisa si es la más larga. |
| `registrarHoraSalida` | Guarda la hora de salida, muestra ambas horas y los segundos, y acumula la estancia. |
| `mostrarResumenEstancias` | Imprime el resumen al salir. |

Se conecta en `src/main.cpp`, en tres puntos:

| Conexión | Dónde | Llamada |
| --- | --- | --- |
| CONEXION 1 | `atenderEntrada`, si `registrarEntrada` devolvió un cajón | `registrarHoraEntrada(cajon)` |
| CONEXION 2 | `atenderSalida`, si `registrarSalida` devolvió un cajón | `registrarHoraSalida(est, cajon)` |
| CONEXION 3 | `terminarPrograma`, al elegir "Salir" | `mostrarResumenEstancias(est)` |

La característica recibe el cajón **por apuntador** (`Cajon*`). Por eso guarda la hora en el cajón real de la matriz y no en una copia.

**¿Qué cambió en el diseño para cumplir los requerimientos de su característica (registros, constantes, funciones)?**

- **`Cajon`:** se agregaron `horaEntrada` y `horaSalida` (`time_t`).
- **`Estacionamiento`:** se agregaron los acumuladores `salidasRegistradas`, `totalSegundos`, `estanciaMasLarga` y `loteEstanciaMasLarga`.
- **Constantes:** se agregó `TAM_TEXTO_HORA` para no escribir el tamaño `9` como número suelto.
- **Módulos 2 y 3:** `registrarEntrada` y `registrarSalida` devuelven un apuntador al cajón que usaron, o `nullptr` si hubo un rechazo. Así `main.cpp` sabe cuándo llamar a la característica.
- **Módulo 3:** `liberarCajon` solo cambia `ocupado` y no borra el código ni la hora de entrada. Sin eso no se podría calcular la estancia.
- La característica no modifica los módulos 1 a 5; solo se llama desde `main.cpp`.

**Pruebas de la característica.**

```
Opcion: 1
Tipo de vehiculo: sedan
Entrada registrada.
Tipo: SEDAN
Codigo del lote: SEDAN-01
Hora de entrada: 23:16:46

...

Opcion: 2
Codigo del lote: suv-01
Salida registrada.
Lote liberado: SUV-01
Hora de entrada: 23:16:46
Hora de salida: 23:16:49
Tiempo en el estacionamiento: 3 segundos

...

Opcion: 2
Codigo del lote: sedan-01
Salida registrada.
Lote liberado: SEDAN-01
Hora de entrada: 23:16:46
Hora de salida: 23:16:53
Tiempo en el estacionamiento: 7 segundos

Opcion: 2
Codigo del lote: compacto-01
Salida registrada.
Lote liberado: COMPACTO-01
Hora de entrada: 23:16:46
Hora de salida: 23:16:53
Tiempo en el estacionamiento: 7 segundos

...

Opcion: 4
--- RESUMEN DE ESTANCIAS ---
Salidas registradas: 3
Estancia mas larga: 7 segundos (SEDAN-01)
Estancia promedio: 5.7 segundos
Fin del programa.
```

`SEDAN-01` y `COMPACTO-01` empatan con 7 segundos, y se muestra el primero (`SEDAN-01`). El promedio es (3 + 7 + 7) / 3 = 5.7 segundos.

Si se elige "Salir" sin haber registrado salidas:

```
--- RESUMEN DE ESTANCIAS ---
No hubo salidas registradas.
Fin del programa.
```

## 8. Corrida del escenario

```

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 3
--- MAPA DEL ESTACIONAMIENTO ---
TIPO          1  2  3
SUV           .  .  -
SEDAN         .  .  -
COMPACTO      .  .  .

X: ocupado   .: libre   -: no existe

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: moto
Entrada rechazada: el tipo MOTO no existe.

Tipos de vehiculos validos:
- SUV
- SEDAN
- COMPACTO

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: suv
Entrada registrada.
Tipo: SUV
Codigo del lote: SUV-01
Hora de entrada: 23:16:46

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: suv
Entrada registrada.
Tipo: SUV
Codigo del lote: SUV-02
Hora de entrada: 23:16:46

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: suv
Entrada rechazada: la zona SUV esta llena.

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: sedan
Entrada registrada.
Tipo: SEDAN
Codigo del lote: SEDAN-01
Hora de entrada: 23:16:46

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: compacto
Entrada registrada.
Tipo: COMPACTO
Codigo del lote: COMPACTO-01
Hora de entrada: 23:16:46

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 3
--- MAPA DEL ESTACIONAMIENTO ---
TIPO          1  2  3
SUV           X  X  -
SEDAN         X  .  -
COMPACTO      X  .  .

X: ocupado   .: libre   -: no existe

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 2
Codigo del lote: suv-01
Salida registrada.
Lote liberado: SUV-01
Hora de entrada: 23:16:46
Hora de salida: 23:16:49
Tiempo en el estacionamiento: 3 segundos

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 2
Codigo del lote: SUV-01
Salida rechazada: el lote SUV-01 esta libre.

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 2
Codigo del lote: SUV-09
Salida rechazada: el codigo SUV-09 no es valido o el lote no existe.

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 2
Codigo del lote: SUV01
Salida rechazada: el codigo SUV01 no es valido o el lote no existe.

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 1
Tipo de vehiculo: suv
Entrada registrada.
Tipo: SUV
Codigo del lote: SUV-01
Hora de entrada: 23:16:49

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 3
--- MAPA DEL ESTACIONAMIENTO ---
TIPO          1  2  3
SUV           X  X  -
SEDAN         X  .  -
COMPACTO      X  .  .

X: ocupado   .: libre   -: no existe

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 2
Codigo del lote: sedan-01
Salida registrada.
Lote liberado: SEDAN-01
Hora de entrada: 23:16:46
Hora de salida: 23:16:53
Tiempo en el estacionamiento: 7 segundos

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 2
Codigo del lote: compacto-01
Salida registrada.
Lote liberado: COMPACTO-01
Hora de entrada: 23:16:46
Hora de salida: 23:16:53
Tiempo en el estacionamiento: 7 segundos

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 9
Opcion no valida: 9. Elige una opcion del 1 al 4.

1. Registrar entrada
2. Registrar salida
3. Mostrar mapa
4. Salir
Opcion: 4
--- RESUMEN DE ESTANCIAS ---
Salidas registradas: 3
Estancia mas larga: 7 segundos (SEDAN-01)
Estancia promedio: 5.7 segundos
Fin del programa.
```

## 9. Receta del menú

```
INICIO
    Declarar est de tipo Estacionamiento (todos los datos viven aqui)
    inicializarCatalogo(est)                              // Modulo 1
    SI NO catalogoEsValido(est) ENTONCES
        Mostrar "Error: el catalogo no es valido."
        TERMINAR
    FIN SI

    REPETIR
        mostrarMenu()
        opcion <- leerEntero("Opcion: ")

        SEGUN opcion
            CASO 1 (Registrar entrada):                   // atenderEntrada
                cajon <- registrarEntrada(est)            // Modulo 2
                SI cajon != nullptr ENTONCES
                    registrarHoraEntrada(cajon)           // CONEXION 1, modulo 6
                FIN SI
            CASO 2 (Registrar salida):                    // atenderSalida
                cajon <- registrarSalida(est)             // Modulo 3 (usa modulo 4)
                SI cajon != nullptr ENTONCES
                    registrarHoraSalida(est, cajon)       // CONEXION 2, modulo 6
                FIN SI
            CASO 3 (Mostrar mapa):
                mostrarMapa(est)                          // Modulo 5
            CASO 4 (Salir):                               // terminarPrograma
                mostrarResumenEstancias(est)              // CONEXION 3, modulo 6
                Mostrar "Fin del programa."
            OTRO CASO:
                avisarOpcionNoValida(opcion)
        FIN SEGUN
    HASTA QUE opcion = 4
FIN
```

## 10. Documentación individual

| Módulo | Documentación |
| --- | --- |
| 1 | [docs/26334/modulo.md](docs/26334/modulo.md) |
| 2 | [docs/26212/modulo.md](docs/26212/modulo.md) |
| 3 | [docs/26221/Modulosalida.md](docs/26221/Modulosalida.md) |
| 4 | [docs/26083](docs/26083) |
| 5 | [docs/26102/modulo.md](docs/26102/modulo.md) |
| 6 | [docs/26141/ModuloEstacionamiento.md](docs/26141/ModuloEstacionamiento.md) |

## 11. Exposición

**Presentación del tema académico:** [demo/tema_academico_equipo3.pptx](demo/tema_academico_equipo3.pptx) (plan B en PDF: [demo/tema_academico_equipo3.pdf](demo/tema_academico_equipo3.pdf))

**¿Quién presenta cada parte?**

| Parte | Integrante |
| --- | --- |
| Tema académico | Manuel Mona Perez y Alan Rodrigo Guardiola Martinez |
| Demostración | Luis Enrique Ruvalcaba Alvarez