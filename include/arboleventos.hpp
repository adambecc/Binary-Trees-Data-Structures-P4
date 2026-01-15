/**
 * @file arboleventos.hpp
 * @brief Fichero de cabecera del TDA ArbolEventos
 * @author TAdam Ben Chacha
 */

#ifndef ARBOLEVENTOS_HPP
#define ARBOLEVENTOS_HPP

#include "evento.hpp"
#include <iostream>

/**
 * @brief T.D.A. ArbolEventos
 * 
 * Una instancia del tipo de datos abstracto ArbolEventos representa una colección
 * de eventos organizados mediante un árbol binario de búsqueda, donde cada nodo
 * contiene un evento y se mantiene el orden cronológico: todos los eventos del
 * subárbol izquierdo son anteriores al evento del nodo actual, y todos los del
 * subárbol derecho son posteriores.
 * 
 * Esta estructura permite insertar, buscar y recorrer eventos de forma eficiente
 * manteniendo el orden cronológico implícito.
 * 
 */
class ArbolEventos {
    private:
        /**
         * @page repArbolEventos Representación del TDA ArbolEventos
         * 
         * @section invArbolEventos Invariante de representación
         * 
         * El invariante es:
         * - Si raiz == nullptr, el árbol está vacío
         * - Para todo nodo n del árbol:
         *   - Todos los eventos en el subárbol izquierdo de n son menores que n->evento
         *   - Todos los eventos en el subárbol derecho de n son mayores que n->evento
         * - No hay eventos duplicados (con la misma fecha)
         * 
         * @section faArbolEventos Función de abstracción
         * 
         * Un objeto válido @e rep del TDA ArbolEventos representa al conjunto de eventos:
         * 
         * {e1, e2, ..., en} donde cada ei está contenido en algún nodo del árbol
         * y se cumple la propiedad de orden del ABB.
         */
        
        /**
         * @brief Nodo del árbol binario
         */
        struct Nodo {
            Evento evento;    ///< Evento almacenado en el nodo
            Nodo* izq;        ///< Puntero al hijo izquierdo
            Nodo* der;        ///< Puntero al hijo derecho

            /**
             * @brief Constructor del nodo
             * @param e Evento a almacenar
             */
            Nodo(const Evento& e) : evento(e), izq(nullptr), der(nullptr) {}
        };

        Nodo* raiz; ///< Puntero a la raíz del árbol

        /**
         * @brief Copia un árbol recursivamente
         * @param nodo Nodo raíz del árbol a copiar
         * @return Puntero a la raíz del nuevo árbol copiado
         */
        Nodo* copiar(Nodo* nodo);

        /**
         * @brief Libera la memoria de un árbol recursivamente
         * @param nodo Nodo raíz del árbol a liberar
         * @post Todos los nodos del árbol son eliminados
         */
        void destruir(Nodo* nodo);

        /**
         * @brief Inserta un evento en el árbol recursivamente
         * @param nodo Nodo actual en la recursión
         * @param e Evento a insertar
         * @return Puntero al nodo (modificado o creado)
         */
        Nodo* insertarRec(Nodo* nodo, const Evento& e);

        /**
         * @brief Busca un evento por fecha recursivamente
         * @param nodo Nodo actual en la recursión
         * @param d Día a buscar
         * @param m Mes a buscar
         * @param a Año a buscar
         * @return Puntero al nodo que contiene el evento, o nullptr si no existe
         */
        Nodo* buscarRec(Nodo* nodo, int d, int m, int a) const;

        /**
         * @brief Calcula la altura del árbol recursivamente
         * @param nodo Nodo actual en la recursión
         * @return Altura del árbol con raíz en nodo
         */
        int alturaRec(Nodo* nodo) const;

        /**
         * @brief Cuenta el número de nodos del árbol recursivamente
         * @param nodo Nodo actual en la recursión
         * @return Número de nodos del árbol con raíz en nodo
         */
        int tamanoRec(Nodo* nodo) const;

        /**
         * @brief Realiza un recorrido inorden recursivo
         * @param nodo Nodo actual en la recursión
         * @param os Flujo de salida donde escribir los eventos
         */
        void inordenRec(Nodo* nodo, std::ostream& os) const;

    public:
        /**
         * @brief Iterador del árbol de eventos (recorrido inorden)
         */
        class Iterator {
        private:
            Nodo** pila;      ///< Pila de nodos para el recorrido
            int tope;         ///< Índice del tope de la pila
            int capacidad;    ///< Capacidad de la pila

            /**
             * @brief Apila todos los nodos izquierdos desde un nodo
             * @param nodo Nodo desde el que comenzar
             */
            void apilarIzquierdos(Nodo* nodo);

        public:
            /**
             * @brief Constructor del iterador
             * @param raiz Raíz del árbol a recorrer
             * @param tam Tamaño del árbol
             * @post Crea un iterador posicionado en el primer elemento (inorden)
             */
            Iterator(Nodo* raiz, int tam);

            /**
             * @brief Destructor del iterador
             */
            ~Iterator();

            /**
             * @brief Comprueba si quedan elementos por recorrer
             * @return true si hay más elementos
             */
            bool hayMas() const;

            /**
             * @brief Obtiene el evento actual y avanza al siguiente
             * @pre hayMas() == true
             * @return Referencia al evento actual
             * @post El iterador avanza al siguiente elemento en inorden
             */
            const Evento& siguiente();
        };

        /**
         * @brief Constructor por defecto
         * @post Crea un árbol vacío
         */
        ArbolEventos();

        /**
         * @brief Constructor de copia
         * @param otro Árbol a copiar
         * @post Crea una copia profunda del árbol
         */
        ArbolEventos(const ArbolEventos& otro);

        /**
         * @brief Destructor
         * @post Libera toda la memoria del árbol
         */
        ~ArbolEventos();

        /**
         * @brief Operador de asignación
         * @param otro Árbol a asignar
         * @return Referencia a este árbol
         * @post Este árbol es una copia del otro
         */
        ArbolEventos& operator=(const ArbolEventos& otro);

        /**
         * @brief Comprueba si el árbol está vacío
         * @return true si el árbol no contiene eventos
         */
        bool estaVacio() const;

        /**
         * @brief Inserta un evento en el árbol
         * @param e Evento a insertar
         * @post El evento se inserta manteniendo el orden del ABB
         * @post Si ya existe un evento con la misma fecha, no se inserta
         */
        void insertar(const Evento& e);

        /**
         * @brief Busca un evento por su fecha
         * @param d Día a buscar
         * @param m Mes a buscar
         * @param a Año a buscar
         * @return Puntero al evento encontrado, o nullptr si no existe
         */
        const Evento* buscar(int d, int m, int a) const;

        /**
         * @brief Calcula la altura del árbol
         * @return Altura del árbol (número de niveles - 1)
         * @post Un árbol vacío tiene altura -1, uno con solo raíz tiene altura 0
         */
        int altura() const;

        /**
         * @brief Calcula el número de eventos en el árbol
         * @return Número de eventos almacenados
         */
        int tamano() const;

        /**
         * @brief Muestra los eventos en orden cronológico
         * @param os Flujo de salida donde escribir
         * @post Escribe todos los eventos en orden cronológico
         */
        void mostrarInorden(std::ostream& os = std::cout) const;

        /**
         * @brief Crea un iterador para recorrer el árbol en orden
         * @return Iterador posicionado en el primer elemento
         */
        Iterator obtenerIterador();

        /**
         * @brief Carga eventos desde un fichero
         * @param nombreFichero Nombre del fichero a leer
         * @return true si se cargó correctamente, false en caso de error
         * @post Los eventos del fichero se insertan en el árbol
         */
        bool cargarDesdeFichero(const std::string& nombreFichero);
};

#endif