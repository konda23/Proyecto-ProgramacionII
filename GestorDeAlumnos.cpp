#include "GestorDeAlumnos.h"

GestorDeAlumnos::GestorDeAlumnos() {
    Total_alumnos = 0;
}

bool GestorDeAlumnos::AgregarAlumno(const string& nombre, float nota) {
    if (Total_alumnos >= Max_alumnos) {
        return false;
    }

    if (nota < 1.0f || nota > 20.0f) {
        return false;
    }

    nombres[Total_alumnos] = nombre;
    notas[Total_alumnos] = nota;
    Total_alumnos++;

    return true;
}

// Método de Selección
void GestorDeAlumnos::Seleccion() {
    for (int i = 0; i < Total_alumnos - 1; ++i) {
        int posMax = i;

        for (int j = i + 1; j < Total_alumnos; ++j) {
            if (notas[j] > notas[posMax]) {
                posMax = j;
            }
        }

        // Intercambiar notas
        float auxNota = notas[i];
        notas[i] = notas[posMax];
        notas[posMax] = auxNota;

        // Intercambiar nombres
        string auxNombre = nombres[i];
        nombres[i] = nombres[posMax];
        nombres[posMax] = auxNombre;
    }
}

int GestorDeAlumnos::getTotalAlumnos() const {
    return Total_alumnos;
}

string GestorDeAlumnos::getNombre(int indice) const {
    if (indice >= 0 && indice < Total_alumnos) {
        return nombres[indice];
    }
    return "";
}

float GestorDeAlumnos::getNota(int indice) const {
    if (indice >= 0 && indice < Total_alumnos) {
        return notas[indice];
    }
    return -1.0f;
}