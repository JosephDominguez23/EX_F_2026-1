#include <iostream>

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

using namespace std;

int calcularFibonacciDesdeArbol(ArbolBinarioBusqueda arbol) {
    NodoArbolBinarioBusqueda *parbol=arbol.raiz;
    if (parbol->izquierda==nullptr and parbol->derecha==nullptr)
        return parbol->elemento.numero;
    ArbolBinarioBusqueda izq,der;
    izq.raiz=parbol->izquierda;
    der.raiz=parbol->derecha;
    return calcularFibonacciDesdeArbol(izq)+calcularFibonacciDesdeArbol(der);
}

void construirArbolFibonacci(NodoArbolBinarioBusqueda *&raiz,int n) {
    plantarNodoArbolBinario(raiz,nullptr,{n},nullptr);
    if (n>1) {
        construirArbolFibonacci(raiz->izquierda,n-1);
        construirArbolFibonacci(raiz->derecha,n-2);
    }
}

int main() {

    //int n=3;
    int n=4;

    ArbolBinarioBusqueda arbol;
    construir(arbol);
    construirArbolFibonacci(arbol.raiz,n);

    cout<<endl<<"Arbol en PreOrden:"<<endl;
    recorrerPreOrden(arbol);
    cout<<endl;
    cout<<"Fibonacci: Fib("<<n<<") = "<<calcularFibonacciDesdeArbol(arbol)<<endl;

    return 0;
}
