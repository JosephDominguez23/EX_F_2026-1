#include <iostream>
#include <iomanip>

#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
using namespace std;

bool tieneMayorPrioridad(ElementoCola &a,ElementoCola &b) {
    if (a.gravedad!=b.gravedad) return a.gravedad>b.gravedad;
    if (a.edad!=b.edad) return a.edad<b.edad;
    return a.horaLlegada<b.horaLlegada;
}

void encolarprioridad(struct Cola &colaTAD,
    const struct ElementoCola & elemento){
    struct NodoCola *nuevo;
    nuevo = new NodoCola{};
    nuevo->elemento = elemento;

    if (esColaVacia(colaTAD)) {
        colaTAD.inicio = nuevo;
        colaTAD.fin = nuevo;
        if (nuevo->elemento.prioridad==1) {
            colaTAD.prio = nuevo;
        }
        colaTAD.longitud++;
    }
    else {
        if (nuevo->elemento.prioridad==1) {
            if (colaTAD.prio!=nullptr) {
                nuevo->siguiente=colaTAD.prio->siguiente;
                colaTAD.prio->siguiente=nuevo;
                if (colaTAD.prio==colaTAD.fin)
                    colaTAD.fin=nuevo;
                colaTAD.prio = nuevo;
            }
            else {
                nuevo->siguiente=colaTAD.inicio;
                colaTAD.inicio = nuevo;
                colaTAD.prio = nuevo;
            }
        }
        else {
            colaTAD.fin->siguiente=nuevo;
            colaTAD.fin = nuevo;
        }
    }
    colaTAD.longitud++;

}

void encolarConPrioridad(ElementoCola &ele,Cola &cola) {
    Cola aux;
    construir(aux);
    bool insertado = false;

    while (!esColaVacia(cola)) {
        ElementoCola actual = desencolar(cola);
        if (!insertado && tieneMayorPrioridad(ele, actual)) {
            encolar(aux, ele);
            insertado = true;
        }
        encolar(aux, actual);
    }
    if (!insertado) encolar(aux, ele);
    while (!esColaVacia(aux))
        encolar(cola, desencolar(aux));
}

void imprimirCola(Cola &cola) {
    cout << "Orden de atencion " << string(40, '=') << endl;
    int turno = 1;
    while (!esColaVacia(cola)) {
        ElementoCola e = desencolar(cola);
        cout << "Turno " << turno++ << ": Ticket #" << e.ticket
             << " [Gravedad=" << e.gravedad
             << ", Edad=" << e.edad
             << ", Llego=" << e.horaLlegada << "]" << endl;
    }
}

int main() {

    Cola cola;
    construir(cola);

    ElementoCola tickets[7]={
        {101, 5, 40, 800},
        {102, 9, 25, 801},
        {103, 9, 60, 810},
        {104, 9,  8, 811},
        {105, 6, 30, 820},
        {106, 6, 30, 821},
        {107, 6, 30, 822}
    };

    for (int i = 0; i < 7; i++) {
        encolarConPrioridad(tickets[i],cola);
    }

    imprimirCola(cola);

    return 0;
}
