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

    if(Total_alumnos <= 0) {
        return;
    }

    for (int i = 0; i < Total_alumnos - 1; ++i) {
        int posMax = i;

        for (int j = i + 1; j < Total_alumnos; ++j) {
            if (notas[j] > notas[posMax]) {
                posMax = j;
            }
        }

        float auxNota = notas[i];
        notas[i] = notas[posMax];
        notas[posMax] = auxNota;

        string auxNombre = nombres[i];
        nombres[i] = nombres[posMax];
        nombres[posMax] = auxNombre;
    }
}

// Copia del metodo de seleccion para el podio
void GestorDeAlumnos::SeleccionParaPodio(string nombresPodio[], float notasPodio[]){

    if (Total_alumnos <= 0) return;

    //Copia
    for (int i = 0; i < Total_alumnos; ++i) {
        nombresPodio[i] = nombres[i];
        notasPodio[i] = notas[i];
    }

    //Metodo de seleccion en la copia
    for (int i = 0; i < Total_alumnos - 1; ++i) {
        int posMax = i;
        for (int j = i + 1; j < Total_alumnos; ++j) {
            if (notasPodio[j] > notasPodio[posMax]) {
                posMax = j;
            }
        }

        float auxNota = notasPodio[i];
        notasPodio[i] = notasPodio[posMax];
        notasPodio[posMax] = auxNota;

        string auxNombre = nombresPodio[i];
        nombresPodio[i] = nombresPodio[posMax];
        nombresPodio[posMax] = auxNombre;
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

bool GestorDeAlumnos::eliminarAlumno(int indice) {
    if (indice < 0 || indice >= Total_alumnos) {
        return false;
    }

    for (int i = indice; i < Total_alumnos - 1; ++i) {
        nombres[i] = nombres[i + 1];
        notas[i] = notas[i + 1];
    }

    Total_alumnos--;
    return true;
}