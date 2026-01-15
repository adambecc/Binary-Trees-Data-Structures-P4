/**
 * @file arboleventos.cpp
 * @brief Implementacion del TDA ArbolEventos
 */

#include "arboleventos.hpp"
#include <fstream>

//metodos privados

ArbolEventos::Nodo* ArbolEventos::copiar(Nodo* nodo) {
    if (nodo == nullptr)
        return nullptr;
    
    Nodo* nuevo = new Nodo(nodo->evento);
    nuevo->izq = copiar(nodo->izq);
    nuevo->der = copiar(nodo->der);
    return nuevo;
}

void ArbolEventos::destruir(Nodo* nodo) {
    if (nodo != nullptr) {
        destruir(nodo->izq);
        destruir(nodo->der);
        delete nodo;
    }
}

ArbolEventos::Nodo* ArbolEventos::insertarRec(Nodo* nodo, const Evento& e) {
    if (nodo == nullptr) {
        return new Nodo(e);
    }
    
    if (e < nodo->evento) {
        nodo->izq = insertarRec(nodo->izq, e);
    } else if (e > nodo->evento) {
        nodo->der = insertarRec(nodo->der, e);
    }
    //si e == nodo->evento, no se inserta (o sea q ya existe!!!!)
    
    return nodo;
}

ArbolEventos::Nodo* ArbolEventos::buscarRec(Nodo* nodo, int d, int m, int a) const {
    if (nodo == nullptr)
        return nullptr;
    
    Evento buscado(d, m, a, "");
    
    if (buscado == nodo->evento)
        return nodo;
    else if (buscado < nodo->evento)
        return buscarRec(nodo->izq, d, m, a);
    else
        return buscarRec(nodo->der, d, m, a);
}

int ArbolEventos::alturaRec(Nodo* nodo) const {
    if (nodo == nullptr)
        return -1;
    
    int altIzq = alturaRec(nodo->izq);
    int altDer = alturaRec(nodo->der);
    
    return 1 + (altIzq > altDer ? altIzq : altDer);
}

int ArbolEventos::tamanoRec(Nodo* nodo) const {
    if (nodo == nullptr)
        return 0;
    
    return 1 + tamanoRec(nodo->izq) + tamanoRec(nodo->der);
}

void ArbolEventos::inordenRec(Nodo* nodo, std::ostream& os) const {
    if (nodo != nullptr) {
        inordenRec(nodo->izq, os);
        os << nodo->evento << std::endl;
        inordenRec(nodo->der, os);
    }
}

//metodos publicos

ArbolEventos::ArbolEventos() : raiz(nullptr) {}

ArbolEventos::ArbolEventos(const ArbolEventos& otro) {
    raiz = copiar(otro.raiz);
}

ArbolEventos::~ArbolEventos() {
    destruir(raiz);
}

ArbolEventos& ArbolEventos::operator=(const ArbolEventos& otro) {
    if (this != &otro) {
        destruir(raiz);
        raiz = copiar(otro.raiz);
    }
    return *this;
}

bool ArbolEventos::estaVacio() const {
    return raiz == nullptr;
}

void ArbolEventos::insertar(const Evento& e) {
    raiz = insertarRec(raiz, e);
}

const Evento* ArbolEventos::buscar(int d, int m, int a) const {
    Nodo* nodo = buscarRec(raiz, d, m, a);
    return (nodo != nullptr) ? &(nodo->evento) : nullptr;
}

int ArbolEventos::altura() const {
    return alturaRec(raiz);
}

int ArbolEventos::tamano() const {
    return tamanoRec(raiz);
}

void ArbolEventos::mostrarInorden(std::ostream& os) const {
    inordenRec(raiz, os);
}

bool ArbolEventos::cargarDesdeFichero(const std::string& nombreFichero) {
    std::ifstream archivo(nombreFichero);
    
    if (!archivo.is_open()) {
        return false;
    }
    
    Evento e;
    while (archivo >> e) {
        insertar(e);
    }
    
    archivo.close();
    return true;
}

//implementacion del iterador

void ArbolEventos::Iterator::apilarIzquierdos(Nodo* nodo) {
    while (nodo != nullptr) {
        if (tope < capacidad - 1) {
            pila[++tope] = nodo;
            nodo = nodo->izq;
        } else {
            break;
        }
    }
}

ArbolEventos::Iterator::Iterator(Nodo* raiz, int tam) {
    capacidad = (tam > 0) ? tam : 1;
    pila = new Nodo*[capacidad];
    tope = -1;
    
    apilarIzquierdos(raiz);
}

ArbolEventos::Iterator::~Iterator() {
    delete[] pila;
}

bool ArbolEventos::Iterator::hayMas() const {
    return tope >= 0;
}

const Evento& ArbolEventos::Iterator::siguiente() {
    Nodo* actual = pila[tope--];
    
    if (actual->der != nullptr) {
        apilarIzquierdos(actual->der);
    }
    
    return actual->evento;
}

ArbolEventos::Iterator ArbolEventos::obtenerIterador() {
    return Iterator(raiz, tamano());
}