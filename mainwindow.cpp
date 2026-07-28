#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //límites de las notas en la interfaz
    ui->doubleSpinBoxNota->setMinimum(1.0);
    ui->doubleSpinBoxNota->setMaximum(20.0);
    ui->doubleSpinBoxNota->setSingleStep(0.5);
    ui->lineEditNombre->setMaxLength(20);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// BOTÓN CALCULAR PODIO
void MainWindow::on_btnCalcularPodio_clicked()
{
    if (gestor.getTotalAlumnos() == 0) {
        QMessageBox::information(this, "Aviso", "No hay alumnos registrados.");
        return;
    }

    // Método de Selección
    gestor.Seleccion();

    // texto para el Top 5
    QString textPodio = "";
    int limitePodio = (gestor.getTotalAlumnos() < 5) ? gestor.getTotalAlumnos() : 5;

    for (int i = 0; i < limitePodio; ++i) {
        QString textoNombre = QString("%1. %2")
                                  .arg(i + 1)
                                  .arg(QString::fromStdString(gestor.getNombre(i)));

        textoNombre = textoNombre.leftJustified(25, ' ');
        textPodio += textoNombre + QString("Nota: %1\n\n").arg(gestor.getNota(i), 0, 'f', 2);
    }

    ui->textPanelPodio->setText(textPodio);

    actualizarListaTodos();
}

// BOTÓN AGREGAR ALUMNO
void MainWindow::on_btnAgregar_clicked()
{
    QString nombre = ui->lineEditNombre->text().trimmed();

    if (nombre.isEmpty()) {
        QMessageBox::warning(this, "Campo vacío", "Por favor ingrese el nombre del alumno.");
        return;
    }

    float nota = static_cast<float>(ui->doubleSpinBoxNota->value());

    bool registrado = gestor.AgregarAlumno(nombre.toStdString(), nota);

    if (!registrado) {
        QMessageBox::warning(this, "Límite / Error",
                             "No se pudo registrar. Alcanzó el máximo de 20 estudiantes.");
        return;
    }

    // Limpiar para el siguiente registro
    ui->lineEditNombre->clear();
    ui->doubleSpinBoxNota->setValue(1.0);
    ui->lineEditNombre->setFocus();

    // Refresca la lista
    actualizarListaTodos();
}

// Funcion para mostrar los datos en pantalla
void MainWindow::actualizarListaTodos()
{
    QString textoLista = "";

    for (int i = 0; i < gestor.getTotalAlumnos(); ++i) {
        QString textoNombre = QString("%1) %2")
                                  .arg(i + 1)
                                  .arg(QString::fromStdString(gestor.getNombre(i)));
        textoNombre = textoNombre.leftJustified(46, ' ');
        textoLista += textoNombre + QString("Nota: %1\n").arg(gestor.getNota(i), 0, 'f', 2);
    }

    ui->textPanelTodos->setText(textoLista);
}

