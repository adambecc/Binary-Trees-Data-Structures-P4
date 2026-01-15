/**
 * @file evento.hpp
 * @brief Fichero de cabecera del TDA Evento
 * @author Adam Ben Chacha
 */

#ifndef EVENTO_HPP
#define EVENTO_HPP

#include <string>
#include <iostream>

/**
 * @brief T.D.A. Evento
 * 
 * Una instancia del tipo de datos abstracto Evento representa un acontecimiento
 * definido por una fecha (dia, mes y año) y una descripcion textual asociada.
 * Este tipo permite almacenar y comparar eventos de forma cronologica.
 * 
 */
class Evento {
private:
    /**
     * @page repEvento Representacion del TDA Evento
     * 
     * @section invEvento Invariante de representacion
     * 
     * El invariante es:
     * - dia >= 1 && dia <= 31
     * - mes >= 1 && mes <= 12
     * - anio >= 0
     * 
     * @section faEvento Funcion de abstraccion
     * 
     * Un objeto valido @e rep del TDA Evento representa al evento:
     * 
     * Evento(rep.dia, rep.mes, rep.anio, rep.descripcion)
     * 
     * que ocurre en la fecha (dia/mes/anio) y tiene la descripcion asociada.
     */
    int dia;          ///< Dia del evento (1-31)
    int mes;          ///< Mes del evento (1-12)
    int anio;         ///< Año del evento
    std::string descripcion; ///< Descripcion textual del evento

public:
    /**
     * @brief Constructor por defecto
     * @post Crea un evento con fecha 1/1/2000 y descripcion vacia
     */
    Evento();

    /**
     * @brief Constructor con parametros
     * @param d Día del evento
     * @param m Mes del evento
     * @param a Año del evento
     * @param desc Descripcion del evento
     * @pre d debe estar entre 1 y 31, m entre 1 y 12, a >= 0
     * @post Crea un evento con la fecha y descripcion especificadas
     */
    Evento(int d, int m, int a, const std::string& desc);

    /**
     * @brief Obtiene el dia del evento
     * @return Dia del evento
     */
    int getDia() const;

    /**
     * @brief Obtiene el mes del evento
     * @return Mes del evento
     */
    int getMes() const;

    /**
     * @brief Obtiene el año del evento
     * @return Año del evento
     */
    int getAnio() const;

    /**
     * @brief Obtiene la descripcion del evento
     * @return Descripcion del evento
     */
    std::string getDescripcion() const;

    /**
     * @brief Establece el dia del evento
     * @param d Nuevo dia
     * @pre d debe estar entre 1 y 31
     * @post Modifica el dia del evento
     */
    void setDia(int d);

    /**
     * @brief Establece el mes del evento
     * @param m Nuevo mes
     * @pre m debe estar entre 1 y 12
     * @post Modifica el mes del evento
     */
    void setMes(int m);

    /**
     * @brief Establece el año del evento
     * @param a Nuevo año
     * @pre a >= 0
     * @post Modifica el año del evento
     */
    void setAnio(int a);

    /**
     * @brief Establece la descripcion del evento
     * @param desc Nueva descripcion
     * @post Modifica la descripcion del evento
     */
    void setDescripcion(const std::string& desc);

    /**
     * @brief Operador de comparacion menor que
     * @param otro Evento con el que comparar
     * @return true si este evento es cronologicamente anterior al otro
     * @post Compara eventos segun su orden cronologico
     */
    bool operator<(const Evento& otro) const;

    /**
     * @brief Operador de comparación mayor que
     * @param otro Evento con el que comparar
     * @return true si este evento es cronológicamente posterior al otro
     */
    bool operator>(const Evento& otro) const;

    /**
     * @brief Operador de igualdad
     * @param otro Evento con el que comparar
     * @return true si ambos eventos tienen la misma fecha
     */
    bool operator==(const Evento& otro) const;

    /**
     * @brief Operador de salida
     * @param os Flujo de salida
     * @param e Evento a escribir
     * @return Referencia al flujo de salida
     * @post Escribe el evento en formato: DD/MM/AAAA - Descripción
     */
    friend std::ostream& operator<<(std::ostream& os, const Evento& e);

    /**
     * @brief Operador de entrada
     * @param is Flujo de entrada
     * @param e Evento a leer
     * @return Referencia al flujo de entrada
     * @post Lee un evento en formato: dia mes anio descripcion
     */
    friend std::istream& operator>>(std::istream& is, Evento& e);
};

#endif