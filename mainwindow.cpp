#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <string>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowIcon(QIcon());

    //limites de las notas en la interfaz
    ui->doubleSpinBoxNota->setMinimum(1.0);
    ui->doubleSpinBoxNota->setMaximum(20.0);
    ui->doubleSpinBoxNota->setSingleStep(0.5);
    ui->lineEditNombre->setMaxLength(20);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Boton para calcular el podio
void MainWindow::on_btnCalcularPodio_clicked()
{

    if (gestor.getTotalAlumnos() == 0) {
        QMessageBox::information(this, "Aviso", "No hay alumnos registrados.");
        return;
    }

    string nombresCopia[20];
    float notasCopia[20];

    gestor.SeleccionParaPodio(nombresCopia, notasCopia);

    // texto para el Top 5
    QString textPodio = "";
    int limitePodio = (gestor.getTotalAlumnos() < 5) ? gestor.getTotalAlumnos() : 5;

    for (int i = 0; i < limitePodio; ++i) {
        QString textoNombre = QString("%1. %2")
                                  .arg(i + 1)
                                  .arg(QString::fromStdString(nombresCopia[i]));

        textoNombre = textoNombre.leftJustified(23, ' ');
        textPodio += textoNombre + QString("Nota: %1\n\n").arg(notasCopia[i], 0, 'f', 2);
    }

    ui->textPanelPodio->setText(textPodio);
}

// Boton para agregar alumnos
void MainWindow::on_btnAgregar_clicked()
{
    QString nombre = ui->lineEditNombre->text().trimmed();

    if (nombre.isEmpty()) {
        QMessageBox::warning(this, "Campo vacío ", "Por favor ingrese el nombre del alumno.");
        return;
    }

    float nota = static_cast<float>(ui->doubleSpinBoxNota->value());

    bool registrado = gestor.AgregarAlumno(nombre.toStdString(), nota);

    if (!registrado) {
        QMessageBox::warning(this, "Límite / Error ",
                             "No se pudo registrar. Alcanzó el máximo de 20 estudiantes.");
        return;
    }

    // Limpiar para el siguiente registro
    ui->lineEditNombre->clear();
    ui->doubleSpinBoxNota->setValue(1.0);
    ui->lineEditNombre->setFocus();

    actualizarListaTodos();
}

// Funcion para mostrar los datos en pantalla y actualizar la lista del registro
void MainWindow::actualizarListaTodos()
{
    QString textoLista = "";

    for (int i = 0; i < gestor.getTotalAlumnos(); ++i) {
        QString textoNombre = QString("%1) %2")
                                  .arg(i + 1)
                                  .arg(QString::fromStdString(gestor.getNombre(i)));
        textoNombre = textoNombre.leftJustified(43, ' ');
        textoLista += textoNombre + QString("Nota: %1\n").arg(gestor.getNota(i), 0, 'f', 2);
    }

    ui->textPanelTodos->setText(textoLista);
}

// Funcion para actualizar la lista del podio

void MainWindow::actualizarListaPodio()
{
    if (gestor.getTotalAlumnos() == 0) {
        ui->textPanelPodio->setText("");
        return;
    }

    QString textPodio = "";
    int limitePodio = (gestor.getTotalAlumnos() < 5) ? gestor.getTotalAlumnos() : 5;

    for (int i = 0; i < limitePodio; ++i) {
        QString textoNombre = QString("%1. %2")
        .arg(i + 1)
            .arg(QString::fromStdString(gestor.getNombre(i)));

        textoNombre = textoNombre.leftJustified(24, ' ');
        textPodio += textoNombre + QString("Nota: %1\n\n").arg(gestor.getNota(i), 0, 'f', 2);
    }

    ui->textPanelPodio->setText(textPodio);
}

//Boton para elminar un alumno
void MainWindow::on_btnEliminarAlumno_clicked()
{
    if (gestor.getTotalAlumnos() == 0) {
        QMessageBox::information(this, "Aviso ", "No hay alumnos para eliminar.");
        return;
    }

    bool ok;
    int numeroLista = QInputDialog::getInt(this, "Eliminar Alumno  ", "Ingresa el número de lista del alumno a eliminar:\n",
                                           1, 1, gestor.getTotalAlumnos(), 1, &ok);

    if (ok) {
        int indiceAEliminar = numeroLista - 1;

        if (gestor.eliminarAlumno(indiceAEliminar)) {
            QMessageBox::information(this, "Éxito ", "Alumno eliminado correctamente.");

            actualizarListaTodos();

        } else {
            QMessageBox::critical(this, "Error ", "No se pudo eliminar el alumno.");
        }
    }
}
