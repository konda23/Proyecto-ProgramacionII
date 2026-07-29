#ifndef GESTORDEALUMNOS_H
#define GESTORDEALUMNOS_H
#include <string>
using namespace std;

class GestorDeAlumnos {
private:
    static const int Max_alumnos = 20;
    string nombres[Max_alumnos];
    float notas[Max_alumnos];
    int Total_alumnos;

public:
    GestorDeAlumnos();

    bool AgregarAlumno(const string& nombre, float nota);
    void Seleccion();
    void SeleccionParaPodio(string nombresPodio[], float notasPodio[]);
    int getTotalAlumnos() const;
    string getNombre(int indice) const;
    float getNota(int indice) const;
    bool eliminarAlumno(int indice);
};

#endif // GESTORDEALUMNOS_H
