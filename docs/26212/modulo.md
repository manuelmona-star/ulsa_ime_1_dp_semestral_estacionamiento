# Documentación del módulo

## 1. Autor

**Nombre:** Romeo  
**Matrícula:** 26212  
**Módulo:** 2. Registro de entrada  
**Archivo de código:** `include/entrada.h`

## 2. Propósito

¿Qué hace tu módulo y para qué le sirve a quien usa el programa?

Mi módulo registra la entrada de un vehículo al estacionamiento. Le pide al usuario el tipo de vehículo, revisa que exista en el catálogo, busca el primer cajón libre de su zona de izquierda a derecha, lo ocupa y le entrega el código del lote donde quedó (por ejemplo, `SUV-01`).

Si el tipo no existe o la zona está llena, rechaza la entrada con un mensaje claro. Así el usuario sabe dónde quedó su vehículo y el programa nunca pone un vehículo en una zona que no le corresponde.

## 3. Entradas y salidas

¿Qué recibe tu módulo (parámetros y datos del teclado) y qué produce (lo que imprime o devuelve)?

**Entradas:**

- Del teclado: el tipo de vehículo (`suv`, `Sedan`, `COMPACTO`...). Se lee con `leerCadena` y no importan mayúsculas o minúsculas.
- Por parámetro: el `Estacionamiento`, **por referencia**, porque el módulo lo modifica al ocupar un cajón.

**Salidas:**

- Si la entrada se acepta, imprime:

  ```
  Entrada registrada.
  Tipo: SUV
  Codigo del lote: SUV-01
  ```

  y devuelve un **apuntador al cajón ocupado**, para que `main.cpp` conecte la característica única (la hora de entrada).
- Si el tipo no existe, imprime el rechazo y la lista de tipos válidos, y devuelve `nullptr`.
- Si la zona está llena, imprime `Entrada rechazada: la zona SUV esta llena.` y devuelve `nullptr`.

**Funciones del módulo:**

| Función | Recibe | Devuelve |
| --- | --- | --- |
| `buscarCajonLibre` | `Estacionamiento&` y la fila (por valor) | `Cajon*` al primer cajón libre, o `nullptr` si la zona está llena |
| `ocuparCajon` | `Cajon*` y el código (`const string&`) | Nada: marca el cajón como ocupado y guarda su código |
| `mostrarEntradaRegistrada` | `const TipoVehiculo*` y `const Cajon*` | Nada: imprime la confirmación |
| `registrarEntrada` | `Estacionamiento&` | `Cajon*` ocupado, o `nullptr` si se rechazó |

**Funciones de otros módulos que reutilizo:** `leerCadena` y `aMayusculas` (`utilerias.h`), `buscarTipo`, `mostrarTiposValidos` y `obtenerFila` (módulo 1), y `generarCodigoLote` (módulo 4).

## 4. Receta

Tu receta en pseudocódigo, escrita antes de programar.

```
FUNCION buscarCajonLibre(est, fila) -> Cajon*
    capacidad <- est.tipos[fila].capacidad
    PARA columna DESDE 0 HASTA capacidad - 1
        SI est.cajones[fila][columna] NO esta ocupado ENTONCES
            DEVOLVER apuntador a est.cajones[fila][columna]
        FIN SI
    FIN PARA
    DEVOLVER nullptr                      // la zona esta llena
FIN FUNCION

PROCEDIMIENTO ocuparCajon(cajon, codigo)
    cajon->ocupado <- verdadero
    cajon->codigoLote <- codigo
FIN PROCEDIMIENTO

PROCEDIMIENTO mostrarEntradaRegistrada(tipo, cajon)
    Mostrar "Entrada registrada."
    Mostrar "Tipo: " + tipo->nombre
    Mostrar "Codigo del lote: " + cajon->codigoLote
FIN PROCEDIMIENTO

FUNCION registrarEntrada(est) -> Cajon*
    nombre <- leerCadena("Tipo de vehiculo: ")

    tipo <- buscarTipo(est, nombre)                    // modulo 1
    SI tipo = nullptr ENTONCES
        Mostrar "Entrada rechazada: el tipo " + MAYUSCULAS(nombre) + " no existe."
        mostrarTiposValidos(est)                       // modulo 1
        DEVOLVER nullptr
    FIN SI

    fila <- obtenerFila(est, tipo)
    cajon <- buscarCajonLibre(est, fila)
    SI cajon = nullptr ENTONCES
        Mostrar "Entrada rechazada: la zona " + tipo->nombre + " esta llena."
        DEVOLVER nullptr
    FIN SI

    columna <- cajon - inicio de la fila est.cajones[fila]
    ocuparCajon(cajon, generarCodigoLote(est, fila, columna))   // modulo 4
    mostrarEntradaRegistrada(tipo, cajon)
    DEVOLVER cajon
FIN FUNCION
```

**¿Probaste tu receta a mano con los datos del escenario? ¿Qué corregiste?**

Sí. La probé con los pasos del escenario:

- `moto` → `buscarTipo` devuelve `nullptr`, se rechaza y se muestran SUV, SEDAN y COMPACTO.
- Primer `suv` → fila 0, la columna 0 está libre → `SUV-01`.
- Segundo `suv` → la columna 0 está ocupada y la 1 libre → `SUV-02`.
- Tercer `suv` → la capacidad de SUV es 2, así que el ciclo solo revisa las columnas 0 y 1. Las dos están ocupadas y devuelve `nullptr`: zona llena.
- Después de sacar `suv-01`, un `suv` nuevo vuelve a ocupar la columna 0 → `SUV-01`.

Lo que corregí:

- Revisé si el ciclo debía llegar hasta `MAX_CAJONES` o hasta la capacidad del tipo. Con `MAX_CAJONES`, el tercer SUV habría ocupado la columna 2, que no existe en la zona SUV. Por eso el ciclo llega hasta la capacidad.
- Para saber la columna del cajón usé la resta de apuntadores (`cajon - est.cajones[fila]`), igual que con la fila del tipo, en lugar de guardar la columna aparte.
- En `estacionamiento.h` había un `};` de más en el `struct Cajon` que no dejaba compilar nada; lo quité.

## 5. Reflexión del semestre

**¿Qué aprendiste en este proyecto?**

Aprendí a usar apuntadores de verdad. Al principio no entendía para qué devolver un `Cajon*` en lugar de una copia, pero en este módulo vi que si ocupo el cajón a través del apuntador se modifica el de la matriz, y que `nullptr` sirve para avisar que algo no se encontró. También aprendí a dividir el programa en módulos con funciones pequeñas, y a ponernos de acuerdo en el equipo sobre qué recibe y qué devuelve cada función para poder trabajar en paralelo.

**De todo lo que aprendiste en el semestre, ¿qué crees que te va a servir más en tu carrera y por qué?**

Pensar la solución antes de programar, con la receta. En Mecatrónica voy a programar sistemas donde un error puede mover un motor o un robot de forma equivocada. Si primero escribo los pasos y los pruebo a mano, encuentro los errores antes de que lleguen al equipo físico.

**¿Qué cambiarías de tu forma de trabajar para el siguiente semestre?**

Empezar antes y hacer commits pequeños desde el inicio, no todo al final. También probaría el programa completo más seguido, porque al juntar las partes de todos aparecieron errores de compilación que habríamos visto antes si integrábamos poco a poco.
