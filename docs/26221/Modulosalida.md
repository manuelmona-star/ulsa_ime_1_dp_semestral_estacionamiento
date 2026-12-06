# Documentación del módulo

<!--
Esta es una plantilla. NO la modifiques.
Cópiala a docs/<matrícula>/modulo.md (por ejemplo, docs/123456/modulo.md)
y llena tu copia. En equipos de cinco, el módulo 6 usa docs/modulo_6/modulo.md.
-->

## 1. Autor

**Nombre:** [Juan Antonio Rodriguez Ziñiga]  
**Matrícula:** [26221]  
**Módulo:** [Registro de salida]  
**Archivo de código:** [Salida.h]

## 2. Propósito

¿Qué hace tu módulo y para qué le sirve a quien usa el programa?

[i módulo registra la salida de un vehículo del estacionamiento. Le pide al usuario el código del lote, localiza el cajón que le corresponde y, si el lote realmente está ocupado, lo libera y confirma la salida en pantalla.

Le sirve a quien usa el programa porque mantiene el estado del estacionamiento correcto: un cajón que queda libre puede volver a ocuparse en una nueva entrada. Además rechaza con un mensaje claro los códigos mal escritos, los lotes que no existen y los lotes que ya estaban libres, para que no se registren salidas falsas.
]

## 3. Entradas y salidas

¿Qué recibe tu módulo (parámetros y datos del teclado) y qué produce (lo que imprime o devuelve)?

[**Entradas:**
- Parámetro: `Estacionamiento& est`, el estacionamiento completo, recibido por referencia para poder modificarlo.
- Teclado: el código del lote (cadena de texto), leído con `leerCadena("Codigo del lote: ")`.

**Salidas:**
- Impresión en pantalla:
  - Si la salida es válida: `Salida registrada.` y `Lote liberado: <código>`.
  - Si el código es inválido o el lote no existe: `Salida rechazada: el codigo X no es valido o el lote no existe.`
  - Si el lote está libre: `Salida rechazada: el lote X esta libre.`
- Valor devuelto: un apuntador `Cajon*` al cajón liberado, o `nullptr` si la salida fue rechazada. Así `main.cpp` puede conectar la característica única (por ejemplo, calcular el tiempo o imprimir un ticket) solo cuando hubo una salida real.
- Efecto en los datos: el campo `ocupado` del cajón cambia a `false`. El código del lote y la hora de entrada se conservan.]

## 4. Receta

Tu receta en pseudocódigo, escrita antes de programar.

```
[|registrarSalida(est):
    codigo = pedir al usuario el código del lote
    cajon = buscarCajonPorCodigo(est, codigo)      // módulo 4

    si cajon es nullptr:
        imprimir "Salida rechazada: código inválido o lote inexistente"
        devolver nullptr

    si cajon->ocupado es falso:
        imprimir "Salida rechazada: el lote está libre"
        devolver nullptr

    liberarCajon(cajon)                            // cajon->ocupado = falso
    mostrarSalidaRegistrada(cajon)                 // confirma la salida
    devolver cajon

liberarCajon(cajon):
    cajon->ocupado = falso                         // no borra otros datos

mostrarSalidaRegistrada(cajon):
    imprimir "Salida registrada."
    imprimir "Lote liberado: " + cajon->codigoLote]
```

**¿Probaste tu receta a mano con los datos del escenario? ¿Qué corregiste?**

[Sí. La probé a mano con tres casos: un código válido de un lote ocupado, un código que no existe y un código de un lote libre. En el primero la receta liberaba el cajón y devolvía el apuntador; en el segundo, el módulo 4 devolvía `nullptr` y se rechazaba; en el tercero, el cajón existía pero `ocupado` era falso y se rechazaba con su propio mensaje.

Al probarla corregí que, en mi primera versión, al liberar el cajón pensaba borrar todos sus datos. Me di cuenta de que entonces la característica única no podría saber la hora de entrada ni el tipo de vehículo, así que cambié `liberarCajon` para modificar únicamente `ocupado`. También separé el mensaje de confirmación en su propia función para mantener `registrarSalida` más corta y legible.
]

## 5. Reflexión del semestre

**¿Qué aprendiste en este proyecto?**

Aprendí a trabajar con apuntadores de forma práctica: entender que `nullptr` significa "no se encontró nada" y que modificar un cajón a través de su apuntador cambia el dato original, no una copia. También aprendí a dividir un programa en módulos que se comunican por medio de lo que devuelven las funciones, y a validar datos antes de actuar sobre ellos. Por último, aprendí que escribir la receta en pseudocódigo antes de programar ayuda a detectar errores de lógica desde el principio.

**De todo lo que aprendiste en el semestre, ¿qué crees que te va a servir más en tu carrera y por qué?**

Creo que lo que más me va a servir es pensar en problemas paso a paso (receta antes del código) y programar de forma modular. En Mecatrónica voy a combinar sensores, actuadores y software, y todo eso se organiza mejor cuando cada parte hace una sola tarea y tiene entradas y salidas claras, como las funciones de este proyecto. Además, el manejo de estados (libre u ocupado, igual que en una máquina de estados) se parece mucho a lo que necesitaré para controlar robots y sistemas automáticos.

**¿Qué cambiarías de tu forma de trabajar para el siguiente semestre?**

Empezaría los proyectos con más anticipación y probaría cada módulo de forma independiente desde que lo escribo, en lugar de esperar a integrarlo con el resto del equipo. También mantendría el código mejor ordenado y con sangría consistente, y me coordinaría antes con mis compañeros para acordar qué devuelve y qué recibe cada función, de modo que la integración final tenga menos problemas.