#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "GestorDeAlumnos.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnCalcularPodio_clicked();
    void on_btnAgregar_clicked();
    void on_btnEliminarAlumno_clicked();

private:
    Ui::MainWindow *ui;
    GestorDeAlumnos gestor;
    void actualizarListaTodos();
    void actualizarListaPodio();
};

#endif // MAINWINDOW_H
