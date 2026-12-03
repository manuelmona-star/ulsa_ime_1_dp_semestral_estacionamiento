# Documentación del módulo

<!--
Esta es una plantilla. NO la modifiques.
Cópiala a docs/<matrícula>/modulo.md (por ejemplo, docs/123456/modulo.md)
y llena tu copia. En equipos de cinco, el módulo 6 usa docs/modulo_6/modulo.md.
-->

## 1. Autor

**Nombre:** Manuel Mona Perez  
**Matrícula:** 26334
**Módulo:** [1]  
**Archivo de código:** catalago.h

## 2. Propósito

¿Qué hace tu módulo y para qué le sirve a quien usa el programa?

Mi módulo se encarga de administrar el catálogo de tipos de vehículos del estacionamiento. Permite registrar los tipos de vehículos disponibles, buscar uno por su nombre sin importar si se escribe en mayúsculas o minúsculas y mostrar los tipos válidos cuando el usuario introduce uno que no existe.

## 3. Entradas y salidas

¿Qué recibe tu módulo (parámetros y datos del teclado) y qué produce (lo que imprime o devuelve)?

Entradas:
- Recibe el nombre del tipo de vehículo que desea buscar el usuario.
- Utiliza el catálogo inicial de vehículos del estacionamiento.

Salidas:
- Devuelve un apuntador al tipo de vehículo encontrado.
- Si el tipo no existe, devuelve nullptr y muestra los tipos válidos disponibles.

## 4. Receta

Tu receta en pseudocódigo, escrita antes de programar.

```
INICIO

1. Copiar los tipos de vehículos del catálogo inicial al estacionamiento.

2. Solicitar al usuario el nombre del tipo de vehículo que desea buscar.

3. Convertir el nombre ingresado a mayúsculas.

4. Recorrer el catálogo de tipos de vehículos.

5. Comparar el nombre ingresado con cada tipo del catálogo.

6. Si encuentra coincidencia:
   - Devolver un apuntador al tipo de vehículo encontrado.

7. Si no encuentra coincidencia:
   - Mostrar los tipos de vehículos válidos.
   - Devolver nullptr.

FIN
```

**¿Probaste tu receta a mano con los datos del escenario? ¿Qué corregiste?**

Sí. Probé la receta utilizando los tipos de vehículos SUV, SEDAN y COMPACTO. Comprobé que al buscar un tipo existente se encuentra correctamente, incluso si se escribe en minúsculas. También consideré el caso de buscar un tipo inexistente, para mostrar los tipos válidos y devolver nullptr.

## 5. Reflexión del semestre

**¿Qué aprendiste en este proyecto?**

Aprendí a trabajar con estructuras, arreglos, funciones, apuntadores y cadenas de texto en C++. También aprendí a organizar un programa en diferentes módulos y a trabajar en equipo para resolver problemas.

**De todo lo que aprendiste en el semestre, ¿qué crees que te va a servir más en tu carrera y por qué?**

Lo que más me servirá será la lógica de programación y la resolución de problemas, porque en Ingeniería Mecatrónica necesitaré desarrollar soluciones, automatizar procesos y trabajar con sistemas electrónicos y mecánicos.

**¿Qué cambiarías de tu forma de trabajar para el siguiente semestre?**

Me gustaría organizar mejor mi tiempo, comenzar los proyectos con anticipación, practicar más programación y revisar constantemente mi código para encontrar y corregir errores.
