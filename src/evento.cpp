/**
 * @file evento.cpp
 * @brief Implementacion del TDA Evento
 */

#include "evento.hpp"
#include <sstream>

Evento::Evento() : dia(1), mes(1), anio(2000), descripcion("") {}

Evento::Evento(int d, int m, int a, const std::string& desc) 
    : dia(d), mes(m), anio(a), descripcion(desc) {}

int Evento::getDia() const {
    return dia;
}

int Evento::getMes() const {
    return mes;
}

int Evento::getAnio() const {
    return anio;
}

std::string Evento::getDescripcion() const {
    return descripcion;
}

void Evento::setDia(int d) {
    dia = d;
}

void Evento::setMes(int m) {
    mes = m;
}

void Evento::setAnio(int a) {
    anio = a;
}

void Evento::setDescripcion(const std::string& desc) {
    descripcion = desc;
}

bool Evento::operator<(const Evento& otro) const {
    if (anio != otro.anio)
        return anio < otro.anio;
    if (mes != otro.mes)
        return mes < otro.mes;
    return dia < otro.dia;
}

bool Evento::operator>(const Evento& otro) const {
    return otro < *this;
}

bool Evento::operator==(const Evento& otro) const {
    return dia == otro.dia && mes == otro.mes && anio == otro.anio;
}

std::ostream& operator<<(std::ostream& os, const Evento& e) {
    os << (e.dia < 10 ? "0" : "") << e.dia << "/"
       << (e.mes < 10 ? "0" : "") << e.mes << "/"
       << e.anio << " - " << e.descripcion;
    return os;
}

std::istream& operator>>(std::istream& is, Evento& e) {
    is >> e.dia >> e.mes >> e.anio;
    is.ignore(); //ignora espacio despues de anio
    std::getline(is, e.descripcion);
    return is;
}