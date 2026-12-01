# CoRe Data Analyzer

## 1. Descripción del proyecto

CoRe Data Analyzer es una aplicación desarrollada en C++ para el laboratorio de investigación informática (CoRe Lab).

El propósito de esta aplicación es administrar observaciones relacionadas con los resultados de las elecciones presidenciales de Estados Unidos de 2008 en tres estados: Pennsylvania (PA), Ohio (OH) y Florida (FL).

El programa simula un Data Frame, donde cada fila representa una observación (condado) y cada columna representa un campo específico de información.

Para desarrollar la aplicación se utilizan estructuras, arreglos, funciones, manejo de archivos CSV y un menú interactivo.

## 2. Campos de información

Cada observación almacena los siguientes datos:

- **ID:** Identificador único de cada observación.
- **State:** Abreviatura del estado al que pertenece el condado.
- **County:** Nombre del condado.
- **Total Votes:** Cantidad total de votos registrados.
- **Democratic Votes:** Cantidad de votos recibidos por el Partido Demócrata.
- **Republican Votes:** Cantidad de votos recibidos por el Partido Republicano.
- **Democratic Share:** Porcentaje de votos correspondiente al Partido Demócrata.

El porcentaje de votos demócratas se calcula automáticamente mediante la siguiente fórmula:

Democratic Share = (Votos Demócratas / Total de Votos) * 100

## 3. Organización de los archivos

El proyecto está dividido en diferentes archivos de código fuente y encabezado. Cada archivo tiene una responsabilidad específica para mantener el programa organizado y facilitar su mantenimiento.

### 3.1 Main.cpp

Este archivo contiene la función principal `main()`, que representa el punto de entrada de la aplicación.

**Funcionalidades implementadas:**

- Crea el objeto DataFrame.
- Inicializa el Data Frame.
- Presenta el menú principal de 11 opciones.
- Permite seleccionar las operaciones disponibles.
- Utiliza una estructura `switch` para ejecutar la opción seleccionada.
- Mantiene el menú activo hasta que el usuario decide salir (opción 11).
- Maneja las entradas incorrectas del menú y pausa entre operaciones mediante `pressAnyKey()`.

### 3.2 Observation.h

Este archivo de encabezado define la estructura Observation.

**Elementos implementados:**

- Declara los siete campos necesarios para almacenar cada observación.
- Utiliza `int` para identificadores y cantidades de votos.
- Utiliza `string` para almacenar los nombres de los estados y condados.
- Utiliza `double` para almacenar el porcentaje de votos demócratas.
- Declara las funciones encargadas de recopilar y mostrar la información de una observación.

### 3.3 Observation.cpp

Este archivo contiene la implementación de las funciones declaradas en `Observation.h`.

**Funciones implementadas:**

- `readObservation()`: Recopila la información de una nueva observación mediante la entrada del usuario.
- `displayObservation()`: Muestra los datos correspondientes a una observación.

**Validaciones realizadas:**

- Comprueba que el identificador sea un número positivo.
- Verifica que el estado sea PA, OH o FL.
- Evita que el nombre del condado esté vacío.
- Comprueba que las cantidades de votos no sean negativas.
- Evita que los votos demócratas superen el total de votos.
- Evita que la suma de votos demócratas y republicanos supere el total.
- Calcula automáticamente el porcentaje de votos demócratas.
- Presenta el porcentaje con dos posiciones decimales.

### 3.4 DataFrame.h

Este archivo de encabezado define la estructura DataFrame y declara las funciones utilizadas para administrar, consultar, guardar, cargar y analizar las observaciones.

**Elementos implementados:**

- Define un arreglo capaz de almacenar hasta 100 observaciones.
- Declara un contador para mantener el número de observaciones almacenadas.
- Declara las funciones necesarias para inicializar, añadir, eliminar, mostrar todas las observaciones o una observación por ID, buscar por estado/condado, guardar/cargar en CSV, generar el histograma y calcular medidas de tendencia central.

### 3.5 DataFrame.cpp

Este archivo contiene la implementación de las operaciones utilizadas para administrar y analizar el Data Frame.

**Funciones implementadas:**

- `initializeDataFrame()`: Inicializa el Data Frame con cero observaciones.
- `addObservation()`: Añade una nueva observación al arreglo, comprueba que no existan identificadores duplicados y evita añadir observaciones cuando alcanza su capacidad máxima.
- `deleteObservation()`: Busca una observación utilizando su identificador único, muestra el estado, condado y total de votos antes de eliminarla, confirma la operación y la elimina desplazando los elementos restantes del arreglo.
- `displayDataFrame()`: Muestra todas las observaciones almacenadas en una tabla organizada junto con la cantidad total registrada.
- `displayObservationById()`: Solicita un identificador único, valida la entrada y muestra los datos de la observación correspondiente o un mensaje de error si no existe.
- `findObservationsByState()`: Busca y muestra en formato de tabla todas las observaciones que coinciden exactamente con el estado indicado.
- `findObservationsByCounty()`: Lee el nombre completo del condado (incluyendo espacios) y muestra todas las coincidencias exactas encontradas.
- `saveObservationsToFile()`: Guarda los registros actuales en `swingStatesDF_50.csv` escribiendo primero la cabecera y luego cada observación separada por comas.
- `loadObservationsFromFile()`: Lee las observaciones desde `swingStatesDF_50.csv`, omite la línea de cabecera, reemplaza el contenido en memoria y limita la carga a un máximo de 100 registros.
- `createHistogram()` *(Bonus)*: Construye una matriz bidimensional de caracteres para mostrar un histograma de 10 intervalos sobre la columna `dem_share`.
- `calculateCentralTendency()`: Valida la columna numérica seleccionada (`total_votes`, `dem_votes`, `rep_votes` o `dem_share`), copia los datos a un arreglo auxiliar, los ordena sin modificar el Data Frame original y calcula la media, mediana y moda.

### 3.6 swingStatesDF_50.csv y README.md

- `swingStatesDF_50.csv`: Archivo de datos separado por comas utilizado por la aplicación para cargar y guardar las observaciones electorales. Debe mantenerse en la carpeta raíz del proyecto junto a los archivos `.cpp` y `.h`.
- `README.md`: Contiene la documentación general del proyecto, los campos de información, la organización de los archivos, las funcionalidades implementadas y las instrucciones necesarias para compilar y ejecutar el programa.

## 4. Funcionalidades principales

La aplicación presenta un menú interactivo con las siguientes 11 opciones:

1. **Añadir observación:** Permite introducir un nuevo registro de un condado.
2. **Eliminar observación:** Permite eliminar un registro utilizando su identificador único y confirma los datos eliminados.
3. **Mostrar Data Frame:** Presenta todas las observaciones almacenadas.
4. **Mostrar una observación:** Busca por identificador único y muestra los datos correspondientes a una observación específica.
5. **Buscar observación por estado:** Busca y muestra todas las observaciones que coinciden con el estado indicado.
6. **Buscar observación por condado:** Busca y muestra todas las observaciones que coinciden con el nombre completo del condado.
7. **Guardar observaciones en archivo:** Guarda las observaciones actuales en `swingStatesDF_50.csv`.
8. **Cargar observaciones desde archivo:** Carga las observaciones desde `swingStatesDF_50.csv` hacia la memoria.
9. **Crear histograma (Bonus):** Genera en consola un histograma de 10 intervalos sobre la columna `dem_share`.
10. **Calcular medidas de tendencia central:** Calcula y muestra la media, mediana y moda de una columna numérica válida.
11. **Salir:** Finaliza la ejecución del programa.

## 5. Validación de datos y manejo de archivos

La aplicación incorpora diferentes validaciones y reglas para evitar que se almacene información incorrecta y garantizar el manejo seguro de los datos:

- Los identificadores deben ser números positivos y no se permiten identificadores duplicados.
- El estado ingresado se convierte automáticamente a mayúsculas antes de comprobar que sea `PA`, `OH` o `FL`, y los nombres de los condados no pueden estar vacíos.
- Las cantidades de votos no pueden ser negativas, los votos demócratas no pueden superar el total de votos y la suma de los votos demócratas y republicanos no puede superar el total.
- Si el total de votos es `0`, el porcentaje demócrata (`democraticShare`) se establece en `0.0` para evitar divisiones entre cero.
- El Data Frame no puede superar su capacidad máxima de 100 observaciones.
- Solo se aceptan opciones enteras válidas del menú (rechazando entradas no numéricas o con caracteres adicionales mediante `cin.fail()` y `cin.peek() != '\n'`), se limpia el búfer de entrada antes de leer cadenas con espacios mediante `getline` y se pausa con `pressAnyKey()` entre operaciones.
- Tanto en la consulta individual por ID (`displayObservationById()`) como en la eliminación (`deleteObservation()`), se valida que el ID ingresado sea numérico y se informa si no se encuentra en el Data Frame.
- En las búsquedas por estado y condado se recorren todas las observaciones activas sin detenerse en la primera coincidencia, mostrando un mensaje descriptivo si no hay resultados.
- Al guardar en `swingStatesDF_50.csv`, se sobrescribe el archivo con la cabecera `id,state,county,total_votes,dem_votes,rep_votes,dem_share` y se reporta un error si el archivo no puede abrirse.
- Al cargar desde `swingStatesDF_50.csv`, se ignora la cabecera y cualquier línea vacía, se conservan los IDs originales y se notifica si el archivo supera las 100 observaciones permitidas.
- En el histograma y en las medidas de tendencia central se verifica primero que existan datos cargados; además, en tendencia central se rechazan columnas no válidas (`id`, `state`, `county` o nombres incorrectos).
- En `calculateCentralTendency()`, la media y la mediana se muestran con dos decimales; la moda reporta `N/A` cuando ningún valor se repite o muestra todos los valores empatados cuando la frecuencia máxima es mayor que uno (con dos decimales en `dem_share` y valores enteros redondeados en columnas de votos).
- En `createHistogram()`, se agrupan los porcentajes de `dem_share` en 10 intervalos (`0-10` a `90-100`) dentro de los límites del arreglo y se dibuja la gráfica con `*` usando una matriz `char[MAX_OBSERVATIONS][10]`.

## 6. Instrucciones de compilación en VS Code

**Requisitos previos:** Tener instalado **Visual Studio Code (VS Code)** con la extensión oficial de **C/C++** (Microsoft) y un compilador compatible con **C++17** (`g++` vía MinGW-w64 en Windows, o Xcode Command Line Tools en Mac). Asegúrate de que el archivo `swingStatesDF_50.csv` esté ubicado en la carpeta raíz del proyecto junto a los archivos `.cpp` y `.h`.

### Windows

1. Abre **VS Code** y selecciona **File > Open Folder...** para abrir la carpeta raíz del proyecto (donde se encuentran `Main.cpp`, `Observation.cpp`, `Observation.h`, `DataFrame.cpp`, `DataFrame.h` y `swingStatesDF_50.csv`).
2. Abre la terminal integrada (**Terminal > New Terminal**).
3. Ejecuta el siguiente comando:

```bash
g++ -Wall -Wextra -std=c++17 Main.cpp Observation.cpp DataFrame.cpp -o CoReDataAnalyzer.exe
```

### Mac / Linux

1. Abre **VS Code** y selecciona **File > Open Folder...** para abrir la carpeta raíz del proyecto (donde se encuentran `Main.cpp`, `Observation.cpp`, `Observation.h`, `DataFrame.cpp`, `DataFrame.h` y `swingStatesDF_50.csv`).
2. Abre la terminal integrada (**Terminal > New Terminal**).
3. Ejecuta el siguiente comando:

```bash
g++ -Wall -Wextra -std=c++17 Main.cpp Observation.cpp DataFrame.cpp -o CoReDataAnalyzer
```

## 7. Instrucciones de ejecución en VS Code

Desde la terminal integrada ubicada en la carpeta raíz del proyecto (donde se encuentra `swingStatesDF_50.csv`):

### Windows

```bash
.\CoReDataAnalyzer.exe
```

### Mac / Linux

```bash
./CoReDataAnalyzer
```

## 8. Conceptos de C++ utilizados

Durante el desarrollo de la aplicación se implementan los siguientes conceptos fundamentales de C++:

- Estructuras (`struct`).
- Arreglos unidimensionales (`arrays`) y arreglos bidimensionales (`char[][]` para el histograma).
- Funciones y paso por referencia.
- Archivos de encabezado (`.h`) y archivos de código fuente (`.cpp`).
- Ciclos repetitivos (`for`, `while` y `do-while`).
- Estructuras condicionales (`if`, `else` y `switch`).
- Manejo de archivos CSV y flujos (`ifstream`, `ofstream` y `stringstream`).
- Lectura de líneas con `getline` y control del búfer de entrada (`cin.ignore`, `cin.peek`).
- Algoritmos de ordenamiento sobre arreglos auxiliares y cálculo de medidas de tendencia central (media, mediana y moda).
- Operaciones de entrada y salida, validación de datos y manejo de errores.
- Administración y persistencia de información.

## 9. Objetivo del proyecto

El objetivo principal de CoRe Data Analyzer es demostrar la aplicación de los conceptos fundamentales de programación en C++ mediante el desarrollo de una herramienta funcional capaz de administrar, persistir y analizar información electoral organizada.

La aplicación establece una base modular para futuras mejoras y la incorporación de nuevas funcionalidades relacionadas con el análisis y la administración de datos.