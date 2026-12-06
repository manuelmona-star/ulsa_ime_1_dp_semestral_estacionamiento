# Documentación del módulo

<!--
Esta es una plantilla. NO la modifiques.
Cópiala a docs/<matrícula>/modulo.md (por ejemplo, docs/123456/modulo.md)
y llena tu copia. En equipos de cinco, el módulo 6 usa docs/modulo_6/modulo.md.
-->

## 1. Autor

**Nombre:** [Alan Rodrigo Guardiola Martinez]
**Matrícula:** [26141]
**Módulo:** Estacionamiento [Base común de datos]
**Archivo de código:** [include/estacionamiento.h]

## 2. Propósito

¿Qué hace tu módulo y para qué le sirve a quien usa el programa?

Este archivo define la información compartida que necesita el simulador: constantes del estacionamiento, los registros `TipoVehiculo`, `Cajon` y `Estacionamiento`, y el catálogo inicial de tipos de vehículo. Los demás módulos usan estos datos para registrar entradas y salidas, buscar cajones y mostrar información.

El archivo no muestra menús ni realiza operaciones por sí solo; sirve como modelo común para organizar los datos del programa.

## 3. Entradas y salidas

¿Qué recibe tu módulo (parámetros y datos del teclado) y qué produce (lo que imprime o devuelve)?

No recibe datos del teclado ni parámetros, y tampoco imprime mensajes. Al incluirlo, los módulos pueden usar sus constantes y tipos de datos. `Estacionamiento` contiene el catálogo, la matriz de cajones y los acumuladores de las estadísticas; `CATALOGO_INICIAL` proporciona los nombres y capacidades iniciales. El módulo de catálogo copia esos valores al estacionamiento al inicializarlo.

## 4. Receta

Tu receta en pseudocódigo, escrita antes de programar.

```
Definir las constantes generales:
    cantidad de tipos = 3
    máximo de cajones por tipo = 3
    dígitos del código de lote = 2
    tamaño del texto de hora = 9

Definir TipoVehiculo:
    guardar nombre y capacidad

Definir Cajon:
    iniciar como libre y sin código
    guardar las horas de entrada y salida

Definir Estacionamiento:
    reservar el catálogo de tipos
    reservar una matriz de cajones, una fila por tipo
    iniciar los acumuladores de salidas y estancias

Definir el catálogo inicial:
    SUV con capacidad 2
    SEDAN con capacidad 2
    COMPACTO con capacidad 3
```

**¿Probaste tu receta a mano con los datos del escenario? ¿Qué corregiste?**

Al revisar el escenario a mano, el catálogo inicial tiene tres tipos y suma siete cajones disponibles: dos para SUV, dos para SEDAN y tres para COMPACTO. La matriz permite representar esas zonas y cada cajón empieza libre. La inicialización que copia el catálogo al estado del estacionamiento la realiza el módulo de catálogo, no este archivo.

## 5. Reflexión del semestre

**¿Qué aprendiste en este proyecto?**

Aprendí a representar la información de un problema mediante estructuras (`struct`), arreglos y constantes, y a compartir ese modelo entre varios módulos. También entendí que separar los datos de las operaciones facilita que cada parte del programa trabaje con la misma información.

**De todo lo que aprendiste en el semestre, ¿qué crees que te va a servir más en tu carrera y por qué?**

Creo que me servirá el diseño modular: en proyectos de mi carrera será importante organizar los datos y definir claramente cómo se comunican las partes de un sistema. Eso facilita mantenerlo, probarlo y trabajar en equipo.

**¿Qué cambiarías de tu forma de trabajar para el siguiente semestre?**

Para el siguiente semestre, definiría desde el inicio los datos compartidos y las interfaces entre módulos con el equipo. También probaría cada parte conforme se integra, en vez de esperar hasta tener todo el programa conectado.