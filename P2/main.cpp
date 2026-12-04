#include <iostream>
using namespace std;

int diferencia(int *mayor,int *menor,int ini,int fin) {
    if (ini>fin) return ini;
    int mid = (ini+fin)/2;
    if (mayor[mid]==menor[mid])
        return diferencia(mayor,menor,mid+1,fin);
    else
        return diferencia(mayor,menor,ini,mid-1);
}

void hallarPaciente(int *triaje,int nTriaje,int *general,int nGeneral,
            int *especialista,int nEspecialista,int &paciente,int &etapa) {
    int pos;
    if (nTriaje>nGeneral) {
        pos=diferencia(triaje,general,0,nGeneral-1);
        paciente=triaje[pos];
        etapa=1;
    } else {
        pos=diferencia(general,especialista,0,nEspecialista-1);
        paciente=general[pos];
        etapa=2;
    }
}

int main() {

    int triaje[]={101,102,103,104,105,106};
    int nTriaje=sizeof(triaje)/sizeof(triaje[0]);
    int general[]={101,102,104,105,106};
    int nGeneral=sizeof(general)/sizeof(general[0]);
    int especialista[]={101,102,104,105,106};
    int nEspecialista=sizeof(especialista)/sizeof(especialista[0]);

    int paciente,etapa;

    hallarPaciente(triaje,nTriaje,general,nGeneral,
            especialista,nEspecialista,paciente,etapa);

    cout << "Paciente: " << paciente << endl;
    if (etapa == 1) cout << "Abandono despues de Triaje" << endl;
    else cout << "Abandono despues de Consulta General" << endl;

    return 0;
}