#include "productioncontroller.h"
#include <QDebug>


ProductionController::ProductionController(QObject *parent)
    : QObject(parent), m_isRunning(false)
{
    m_pipeManager = new PipeManager(this);
    setupBuffers();
    setupStations();
    setupPipes();
    connectStationsToBuffers();

}

void ProductionController::connectStationsToBuffers()
{
    // Conectar señales de buffers para tracking
    for (int i = 0; i < m_buffers.size(); ++i) {
        Buffer* buffer = m_buffers[i];

        connect(buffer, &Buffer::componentAdded, this, [this, i]() {
            emit bufferUpdated(i + 1);
        });

        connect(buffer, &Buffer::componentRemoved, this, [this, i]() {
            emit bufferUpdated(i + 1);
        });
    }
}


ProductionController::~ProductionController()
{
    stopProduction();
    qDeleteAll(m_stations);
    qDeleteAll(m_buffers);
    qDeleteAll(m_productsInProcess);
}

void ProductionController::setupBuffers()
{
    m_buffers.append(new Buffer(1, 10, this));
    m_buffers.append(new Buffer(2, 8, this));
    m_buffers.append(new Buffer(3, 8, this));
    m_buffers.append(new Buffer(4, 8, this));
    m_buffers.append(new Buffer(5, 8, this));
    m_buffers.append(new Buffer(6, 15, this));

    for (Buffer* buffer : m_buffers) {
        emit bufferCreated(buffer->id(), buffer->capacity());
    }
}

void ProductionController::setupStations()
{
    m_stations.append(new Station(1, "Ensamblaje", m_buffers[0], m_buffers[1], this));
    m_stations.append(new Station(2, "Inspección", m_buffers[1], m_buffers[2], this));
    m_stations.append(new Station(3, "Pintado", m_buffers[2], m_buffers[3], this));
    m_stations.append(new Station(4, "Pruebas", m_buffers[3], m_buffers[4], this));
    m_stations.append(new Station(5, "Empaquetado", m_buffers[4], m_buffers[5], this));

    for (Station* station : m_stations) {
        emit stationCreated(station->getId(), station->getName());
    }
}

void ProductionController::setupPipes()
{
    for (int i = 0; i < m_stations.size(); ++i) {
        m_pipeManager->createPipe(i, i + 1);
    }
}

void ProductionController::startProduction()
{
    if (m_isRunning) return;

    m_isRunning = true;
    for (Station* station : m_stations) {
        station->start();
    }
    emit productionStarted();
}

void ProductionController::stopProduction()
{
    if (!m_isRunning) return;

    m_isRunning = false;

    // Primero despertar todos los hilos si están pausados
    for (Station* station : m_stations) {
        station->resume();  // Despertar si está pausado
    }

    // Liberar todos los buffers para desbloquear estaciones
    for (Buffer* buffer : m_buffers) {
        buffer->forceRelease();
    }

    // Esperar un poco para que se desbloqueen
    QThread::msleep(100);

    // Luego detenerlos
    for (Station* station : m_stations) {
        station->stop();
    }

    // Esperar a que terminen con timeout
    for (Station* station : m_stations) {
        if (!station->wait(2000)) {
            qWarning() << "Station" << station->getId() << "no se detuvo a tiempo, terminando forzadamente";
            station->terminate();
            station->wait();
        }
    }

    emit productionStopped();
}

void ProductionController::pauseProduction()
{
    for (Station* station : m_stations) {
        station->pause();
    }
}

void ProductionController::resumeProduction()
{
    for (Station* station : m_stations) {
        station->resume();
    }
}

void ProductionController::addProduct(Product* product)
{
    m_productsInProcess.append(product);
    if (!m_buffers.isEmpty()) {
        m_buffers[0]->addComponent(product);
    }
}
