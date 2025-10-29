#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "station.h"
#include "buffer.h"
#include "product.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Slots para los botones de la UI
    void on_startButton_clicked();
    void on_stopButton_clicked();

    // Slots para recibir señales del backend
    void updateStationStatus(int stationId, const QString &status, int progress);
    void updateBufferCount(int bufferId, int newCount);
    void appendLogMessage(const QString &message);

private:
    void setupSimulation();
    void cleanupSimulation();

    Ui::MainWindow *ui;

    // Punteros a todos los objetos de la simulación
    QList<Station*> m_stations;
    QList<Buffer*> m_buffers;
    QList<Product*> m_productPrototypes;
};
#endif // MAINWINDOW_H
