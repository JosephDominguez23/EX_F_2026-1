#include <algorithm>
#include <iostream>
using namespace std;

void merge(int *datos,int ini,int mid,int fin,int &inversiones) {
    int lizq=mid-ini+1;
    int lder=fin-mid;
    int izq[lizq+1],der[lizq+1];
    for(int i=ini;i<=mid;i++) {
        izq[i-ini]=datos[i];
    }
    for(int i=mid+1;i<=fin;i++) {
        der[i-mid-1]=datos[i];
    }
    izq[lizq]=INT_MAX;
    der[lder]=INT_MAX;
    int p=0,q=0;
    for(int i=ini;i<=fin;i++) {
        if (izq[p]<=der[q]) {
            datos[i]=izq[p++];
        } else {
            datos[i]=der[q++];
            inversiones+=lizq-p;
        }
    }
}

void mergeSort(int *datos,int ini,int fin,int &inversiones) {
    if (ini == fin) return;
    int mid = (ini+fin)/2;
    mergeSort(datos,ini,mid,inversiones);
    mergeSort(datos,mid+1,fin,inversiones);
    merge(datos,ini,mid,fin,inversiones);
}

int main() {

    //int datos[]={3,1,4,2,3,1,4,2};
    //int datos[]={1,2,3,4,2,1};
    int datos[]={1,2,3,4,4};
    int n=sizeof(datos)/sizeof(datos[0]);
    int inversiones=0;

    mergeSort(datos,0,n-1,inversiones);

    cout<<"Cantidad de inversiones: "<<inversiones<<endl;

    return 0;
}