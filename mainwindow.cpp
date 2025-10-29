#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stopButton->setEnabled(false);
}

MainWindow::~MainWindow()
{
    cleanupSimulation(); // Asegurarse de detener los hilos
    delete ui;
}

void MainWindow::on_startButton_clicked()
{
    ui->logTextEdit->clear();
    setupSimulation(); // Crea los objetos de la simulación

    // Conectar señales de los objetos a los slots de la UI
    for (Buffer* buffer : m_buffers) {
        connect(buffer, &Buffer::countChanged, this, &MainWindow::updateBufferCount);
        // Actualizar UI con estado inicial
        updateBufferCount(buffer->id(), buffer->count());
    }
    for (Station* station : m_stations) {
        connect(station, &Station::statusChanged, this, &MainWindow::updateStationStatus);
        connect(station, &Station::logMessage, this, &MainWindow::appendLogMessage);
        station->start(); // Iniciar el hilo de la estación
    }

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(true);
}

void MainWindow::on_stopButton_clicked()
{
    appendLogMessage("--- STOPPING SIMULATION ---");
    cleanupSimulation();
    ui->startButton->setEnabled(true);
    ui->stopButton->setEnabled(false);
}

// --- SLOTS DE ACTUALIZACIÓN DE UI ---

void MainWindow::updateStationStatus(int stationId, const QString &status, int progress)
{
    if (stationId == 1) {
        ui->station1_statusLabel->setText(status);
        ui->station1_progressBar->setValue(progress);
    } else if (stationId == 2) {
        ui->station2_statusLabel->setText(status);
        ui->station2_progressBar->setValue(progress);
    }
}

void MainWindow::updateBufferCount(int bufferId, int newCount)
{
    Buffer* buffer = m_buffers[bufferId-1]; // Asumiendo que los IDs son 1, 2, 3...
    int cap = buffer->capacity();
    int progress = (100 * newCount) / cap;

    if (bufferId == 1) {
        ui->buffer1_countLabel->setText(QString("%1 / %2").arg(newCount).arg(cap));
        ui->buffer1_progressBar->setValue(progress);
    } else if (bufferId == 2) {
        // ... para buffer 2 ...
    } else if (bufferId == 3) {
        // ... para buffer 3 ...
    }
}

void MainWindow::appendLogMessage(const QString &message)
{
    ui->logTextEdit->append(message);
}

// --- MÉTODOS DE GESTIÓN ---

void MainWindow::setupSimulation()
{
    // Limpiar simulación anterior si existe
    cleanupSimulation();

    // Crear prototipos de productos
    QMap<int, int> times = {{1, 5}, {2, 3}};
    m_productPrototypes.append(new Product(201, "ProductoA", times));

    // Crear buffers
    m_buffers.append(new Buffer(1, 10, this)); // ID 1
    m_buffers.append(new Buffer(2, 5, this));  // ID 2
    m_buffers.append(new Buffer(3, 10, this)); // ID 3

    // Crear estaciones
    m_stations.append(new Station(1, m_buffers[0], m_buffers[1], this));
    m_stations.append(new Station(2, m_buffers[1], m_buffers[2], this));

    // Llenar buffer inicial
    for (int i = 0; i < 5; ++i) {
        m_buffers[0]->addComponent(m_productPrototypes[0]);
    }
}

void MainWindow::cleanupSimulation()
{
    for (Station* station : m_stations) {
        station->stop();
        station->wait(); // Esperar a que el hilo termine
    }
    // qDeleteAll libera la memoria de todos los punteros en las listas
    qDeleteAll(m_stations);
    m_stations.clear();
    qDeleteAll(m_buffers);
    m_buffers.clear();
    qDeleteAll(m_productPrototypes);
    m_productPrototypes.clear();
}
