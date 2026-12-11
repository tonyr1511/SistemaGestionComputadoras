# Sistema de Gestión de Computadoras

## Información del estudiante

- **Nombre:** Erick Joendry Belis Rodríguez
- **Matrícula:** 2025-3153
- **Asignatura:** Lógica de Programación
- **Profesor:** Gamalier Reyes del Carmen

## Descripción del caso

Este proyecto consiste en desarrollar un sistema de gestión de computadoras para el Centro Educativo Los Sabios utilizando el lenguaje de programación C++. El programa permite registrar computadoras, consultar sus datos, asignarlas, liberarlas, reportar daños y repararlas.

También permite administrar varios equipos mediante un menú interactivo, facilitando el control de la disponibilidad y el estado de las computadoras del laboratorio.

## Datos de entrada

El programa solicita los siguientes datos:

- Código de identificación de cada computadora.
- Marca de la computadora.
- Capacidad de memoria RAM expresada en GB.
- Código de la computadora que se desea seleccionar para realizar una operación.

## Procesamiento

El sistema realiza las siguientes operaciones:

- Registra las computadoras mediante la clase `Computadora`.
- Valida que la memoria RAM sea un número mayor que cero.
- Almacena los objetos en un `vector`.
- Permite agregar nuevas computadoras mediante `push_back()`.
- Busca y selecciona computadoras utilizando su código.
- Comprueba que una computadora esté disponible y no esté dañada antes de asignarla.
- Permite liberar las computadoras que se encuentran ocupadas.
- Permite reportar daños en las computadoras.
- Permite reparar las computadoras que presentan daños.
- Muestra la información y el estado de todas las computadoras registradas.

## Datos de salida

El programa muestra:

- Código de identificación de cada computadora.
- Marca del equipo.
- Capacidad de memoria RAM.
- Estado de disponibilidad: disponible u ocupada.
- Estado de daño: dañada o sin daños.
- Mensajes de confirmación cuando se realiza una operación correctamente.
- Mensajes de advertencia cuando una operación no se puede realizar.
- Lista completa de las computadoras registradas.

## Evidencias del funcionamiento

### 1. Menú principal

![Menú principal](SistemaGestionComputadoras/capturas/01-menu-principal.png)

### 2. Lista de computadoras registradas

![Lista de computadoras](SistemaGestionComputadoras/capturas/02-lista-computadoras.png)

### 3. Asignación de computadora

![Asignación de computadora](SistemaGestionComputadoras/capturas/03-asignacion-computadora.png)

### 4. Reporte de daño y reparación

![Reporte de daño y reparación](SistemaGestionComputadoras/capturas/04-reporte-daño-y-reparacion.png)

## Archivo fuente

El código fuente del proyecto se encuentra en el archivo `SistemaGestionComputadoras.cpp`.

## Tecnologías utilizadas

- Lenguaje de programación C++.
- Microsoft Visual Studio Community.
