# Práctica 4 - Gestión de Eventos con Árbol Binario de Búsqueda

**Asignatura:** Estructura de Datos  
**Curso:** 2025/2026  
**Universidad de Granada**

## Descripción

Sistema de gestión de eventos implementado mediante un Árbol Binario de Búsqueda (ABB). Los eventos se organizan cronológicamente y pueden cargarse desde ficheros, insertarse manualmente, buscarse por fecha y recorrerse en orden.

## Estructura del Proyecto

```
apellidos_nombre_p4/
├── include/
│   ├── evento.h
│   └── arboleventos.h
├── src/
│   ├── evento.cpp
│   ├── arboleventos.cpp
│   └── main.cpp
├── build/
├── datos/
│   └── eventos.txt
├── doc/
├── Makefile
├── Doxyfile
└── README.md
```

## Compilación

### Compilar el proyecto
```bash
make
```

### Ejecutar el programa
```bash
./gestion_eventos
```

### Generar documentación
```bash
doxygen Doxyfile
```
La documentación se generará en `doc/html/index.html`

### Limpiar archivos generados
```bash
make clean      
```

## Uso del Programa

El programa ofrece un menú interactivo con las siguientes opciones:

1. **Cargar eventos desde fichero**: Lee un fichero con formato `dia mes año descripcion`
2. **Insertar evento manualmente**: Permite añadir un evento introduciendo sus datos
3. **Buscar evento por fecha**: Localiza un evento específico por su fecha
4. **Mostrar todos los eventos**: Muestra los eventos en orden cronológico
5. **Mostrar información del árbol**: Indica tamaño, altura y si está vacío
6. **Recorrer con iterador**: Utiliza el iterador para mostrar eventos ordenados

## Formato del Fichero de Eventos

El fichero de entrada debe tener el siguiente formato (un evento por línea):

```
dia mes año descripcion_del_evento
```

**Ejemplo** (`datos/eventos.txt`):
```
12 10 2025 Examen de Estructura de Datos
05 11 2025 Entrega practica de arboles binarios
21 09 2025 Inicio del curso academico
```

## Características Implementadas

### TDA Evento
- Representa un evento con fecha (día/mes/año) y descripción
- Operadores de comparación para ordenación cronológica
- Operadores de entrada/salida

### TDA ArbolEventos
- Implementación completa de Árbol Binario de Búsqueda
- Inserción respetando orden cronológico
- Búsqueda eficiente por fecha
- Cálculo de altura y tamaño
- Recorrido inorden (orden cronológico)
- Iterador para recorrido controlado
- Carga desde ficheros
- Gestión correcta de memoria dinámica

## Documentación

La documentación completa del código está generada con **Doxygen** e incluye:

- Definición de los TDA en lenguaje natural
- Especificación de todas las operaciones
- Invariantes de representación
- Funciones de abstracción
- Precondiciones y postcondiciones
- Documentación de parámetros y valores de retorno

## Requisitos

- Compilador C++ con soporte para C++11 o superior (g++)
- Make
- Doxygen (opcional, para generar documentación)

## Autor

Adam Ben Chacha 
Universidad de Granada  

## Notas Técnicas

### Invariante del ABB
El árbol mantiene la propiedad: para cada nodo, todos los eventos del subárbol izquierdo son cronológicamente anteriores y todos los del subárbol derecho son posteriores.

### Gestión de Memoria
- Uso de constructores de copia y operadores de asignación correctos
- Destructor que libera toda la memoria recursivamente
- Prevención de fugas de memoria

### Recursividad
Todas las operaciones del árbol están implementadas de forma recursiva:
- Inserción
- Búsqueda
- Cálculo de altura
- Cálculo de tamaño
- Recorridos
- Copia y destrucción