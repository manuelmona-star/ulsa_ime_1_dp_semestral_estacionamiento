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
[Inserta aquí tu respuesta]
```

**¿Probaste tu receta a mano con los datos del escenario? ¿Qué corregiste?**

[Inserta aquí tu respuesta]

## 5. Reflexión del semestre

**¿Qué aprendiste en este proyecto?**

[Inserta aquí tu respuesta]

**De todo lo que aprendiste en el semestre, ¿qué crees que te va a servir más en tu carrera y por qué?**

[Inserta aquí tu respuesta]

**¿Qué cambiarías de tu forma de trabajar para el siguiente semestre?**

[Inserta aquí tu respuesta]
