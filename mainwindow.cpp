#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "datapersistence.h"
#include <QMessageBox>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupUI();

    m_productionTimer = new QTimer(this);
    connect(m_productionTimer, &QTimer::timeout, this, &MainWindow::produceProducts);

    m_threadMonitorTimer = new QTimer(this);
    connect(m_threadMonitorTimer, &QTimer::timeout, this, &MainWindow::updateThreadList);

    connect(&Logger::instance(), &Logger::newLogEntry,
            this, &MainWindow::appendLogMessage);

    setupAnimationArea();
}

MainWindow::~MainWindow()
{
    cleanupSimulation();
    delete ui;
}

void MainWindow::setupUI()
{
    setWindowTitle("Simulador de Línea de Producción de Electrodomésticos");
    ui->stopButton->setEnabled(false);
    ui->pauseButton->setEnabled(false);
    ui->addProductButton->setEnabled(false);
}

void MainWindow::setupAnimationArea()
{
    // Crear la escena de animación avanzada
    AnimationScene* animScene = new AnimationScene(ui->animationWidget);

    // Layout para el widget de animación
    QVBoxLayout* layout = new QVBoxLayout(ui->animationWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(animScene);

    m_animationManager = new AnimationManager(animScene, this);

    // Iniciar animación
    animScene->startAnimation();
}

void MainWindow::on_startButton_clicked()
{
    ui->logTextEdit->clear();
    Logger::instance().log("SISTEMA INICIANDO", LOG_INFO);
    appendLogMessage("=== INICIANDO SIMULACIÓN ===");

    setupSimulation();

    if (m_controller) {
        // Conectar señales de buffers
        for (Buffer* buffer : m_controller->getBuffers()) {
            connect(buffer, &Buffer::countChanged, this, &MainWindow::updateBufferCount);
            updateBufferCount(buffer->id(), buffer->count());
        }

        // Conectar señales de estaciones
        for (Station* station : m_controller->getStations()) {
            connect(station, &Station::statusChanged, this, &MainWindow::updateStationStatus);
            connect(station, &Station::logMessage, this, &MainWindow::appendLogMessage);
            connect(station, &Station::productProcessed, this, &MainWindow::onProductProcessed);
        }

        m_controller->startProduction();
    }

    // Iniciar hilos de mantenimiento
    if (m_cleanThread) {
        m_threadManager->registerThread(m_cleanThread, "GeneralCleanThread");
        m_cleanThread->start();
    }

    if (m_logsThread) {
        m_threadManager->registerThread(m_logsThread, "GeneralLogsThread");
        m_logsThread->start();
    }

    if (m_statsThread) {
        connect(m_statsThread, &GeneralStatsThread::statsUpdated, this, &MainWindow::onStatsUpdated);
        m_threadManager->registerThread(m_statsThread, "GeneralStatsThread");
        m_statsThread->start();
    }

    // Registrar estaciones en el thread manager
    for (Station* station : m_controller->getStations()) {
        m_threadManager->registerThread(station, QString("Station_%1_%2")
                                                     .arg(station->getId())
                                                     .arg(station->getName()));
    }

    m_productionTimer->start(8000);
    m_threadMonitorTimer->start(5000);

    ui->startButton->setEnabled(false);
    ui->stopButton->setEnabled(true);
    ui->pauseButton->setEnabled(true);
    ui->addProductButton->setEnabled(true);

    Logger::instance().log("Sistema iniciado correctamente", LOG_SUCCESS);
}

void MainWindow::on_stopButton_clicked()
{
    Logger::instance().log("DETENIENDO SISTEMA", LOG_WARNING);
    appendLogMessage("=== DETENIENDO SIMULACIÓN ===");

    // Deshabilitar botones inmediatamente
    ui->stopButton->setEnabled(false);
    ui->pauseButton->setEnabled(false);
    ui->addProductButton->setEnabled(false);

    m_productionTimer->stop();
    m_threadMonitorTimer->stop();

    // Asegurar que no está pausado antes de detener
    if (m_isPaused) {
        m_isPaused = false;
        if (m_controller) {
            m_controller->resumeProduction();
        }
        if (m_cleanThread) m_cleanThread->resume();
        if (m_logsThread) m_logsThread->resume();
        if (m_statsThread) m_statsThread->resume();
    }

    // Esperar un poco para que se reanuden
    QThread::msleep(200);

    // Ahora limpiar
    cleanupSimulation();

    ui->startButton->setEnabled(true);
    ui->pauseButton->setText("⏸ Pausar");

    Logger::instance().log("Sistema detenido correctamente", LOG_SUCCESS);
}

void MainWindow::on_pauseButton_clicked()
{
    if (!m_isPaused) {
        m_isPaused = true;
        ui->pauseButton->setText("▶ Reanudar");
        m_productionTimer->stop();

        if (m_controller) {
            m_controller->pauseProduction();
        }

        // Pausar hilos de mantenimiento también
        if (m_cleanThread) {
            m_cleanThread->pause();
        }
        if (m_logsThread) {
            m_logsThread->pause();
        }
        if (m_statsThread) {
            m_statsThread->pause();
        }

        Logger::instance().log("⏸ Simulación PAUSADA", LOG_WARNING);
        appendLogMessage("=== SISTEMA PAUSADO ===");
    } else {
        m_isPaused = false;
        ui->pauseButton->setText("⏸ Pausar");
        m_productionTimer->start(8000);

        if (m_controller) {
            m_controller->resumeProduction();
        }

        // Reanudar hilos de mantenimiento
        if (m_cleanThread) {
            m_cleanThread->resume();
        }
        if (m_logsThread) {
            m_logsThread->resume();
        }
        if (m_statsThread) {
            m_statsThread->resume();
        }

        Logger::instance().log("▶ Simulación REANUDADA", LOG_SUCCESS);
        appendLogMessage("=== SISTEMA REANUDADO ===");
    }
}

void MainWindow::on_addProductButton_clicked()
{
    if (!m_controller) {
        appendLogMessage("✗ Error: Sistema no iniciado");
        return;
    }

    QMap<int, int> times;
    times[1] = 5;
    times[2] = 4;
    times[3] = 3;
    times[4] = 4;
    times[5] = 3;

    Product* newProduct = new Product(++m_productCounter, "Electrodoméstico", times);
    m_products.append(newProduct);

    m_controller->addProduct(newProduct);

    // AGREGAR A LA ANIMACIÓN
    if (m_animationManager) {
        m_animationManager->addProduct(newProduct, 0);
    }

    Logger::instance().log(QString("✓ Producto #%1 agregado manualmente").arg(m_productCounter),
                           LOG_SUCCESS);
    appendLogMessage(QString("✓ Producto #%1 agregado manualmente al sistema").arg(m_productCounter));
}

void MainWindow::on_saveStateButton_clicked()
{
    saveState();
    QMessageBox::information(this, "Guardar Estado",
                             "Estado del sistema guardado exitosamente en simulation_state.json",
                             QMessageBox::Ok);
}


void MainWindow::on_loadStateButton_clicked()
{
    loadState();
    QMessageBox::information(this, "Cargar Estado",
                             "Estado del sistema cargado exitosamente desde simulation_state.json",
                             QMessageBox::Ok);
}

void MainWindow::updateStationStatus(int stationId, const QString &status, int progress)
{
    QString labelText = QString("Estado: %1 - %2%").arg(status).arg(progress);

    bool isProcessing = (status == "Processing" || status == "Blocked");

    // Actualizar animación
    if (m_animationManager) {
        m_animationManager->updateStationStatus(stationId, isProcessing, progress);
    }

    switch(stationId) {
    case 1:
        ui->station1_statusLabel->setText(labelText);
        ui->station1_progressBar->setValue(progress);
        break;
    case 2:
        ui->station2_statusLabel->setText(labelText);
        ui->station2_progressBar->setValue(progress);
        break;
    case 3:
        ui->station3_statusLabel->setText(labelText);
        ui->station3_progressBar->setValue(progress);
        break;
    case 4:
        ui->station4_statusLabel->setText(labelText);
        ui->station4_progressBar->setValue(progress);
        break;
    case 5:
        ui->station5_statusLabel->setText(labelText);
        ui->station5_progressBar->setValue(progress);
        break;
    }
}

void MainWindow::updateBufferCount(int bufferId, int newCount)
{
    if (!m_controller || bufferId < 1 || bufferId > m_controller->getBuffers().size()) return;

    Buffer* buffer = m_controller->getBuffers()[bufferId - 1];
    int cap = buffer->capacity();
    int progress = (cap > 0) ? (100 * newCount) / cap : 0;

    QString countText = QString("%1 / %2").arg(newCount).arg(cap);

    // Actualizar animación
    if (m_animationManager) {
        m_animationManager->updateBufferCount(bufferId, newCount);
    }

    switch(bufferId) {
    case 1:
        ui->buffer1_countLabel->setText(countText);
        ui->buffer1_progressBar->setValue(progress);
        break;
    case 2:
        ui->buffer2_countLabel->setText(countText);
        ui->buffer2_progressBar->setValue(progress);
        break;
    case 3:
        ui->buffer3_countLabel->setText(countText);
        ui->buffer3_progressBar->setValue(progress);
        break;
    case 4:
        ui->buffer4_countLabel->setText(countText);
        ui->buffer4_progressBar->setValue(progress);
        break;
    case 5:
        ui->buffer5_countLabel->setText(countText);
        ui->buffer5_progressBar->setValue(progress);
        break;
    case 6:
        ui->buffer6_countLabel->setText(countText);
        ui->buffer6_progressBar->setValue(progress);
        break;
    }

    if (m_statsThread) {
        m_statsThread->incrementBufferOperations();
    }
}

void MainWindow::appendLogMessage(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    ui->logTextEdit->append(QString("[%1] %2").arg(timestamp).arg(message));
}

void MainWindow::onProductProcessed(int stationId)
{
    if (m_statsThread) {
        m_statsThread->incrementProductCount(stationId);
    }
}

void MainWindow::onStatsUpdated(const SystemStats &stats)
{
    ui->totalProductsLabel->setText(QString::number(stats.totalProductsProcessed));
    ui->bufferOpsLabel->setText(QString::number(stats.totalBufferOperations));

    QString stationStats = "📊 Estadísticas por estación: ";
    if (stats.stationProductCount.isEmpty()) {
        stationStats += "Sin datos aún";
    } else {
        for (auto it = stats.stationProductCount.begin();
             it != stats.stationProductCount.end(); ++it) {
            stationStats += QString("Est. %1: %2 productos | ")
                                .arg(it.key()).arg(it.value());
        }
    }
    ui->stationStatsLabel->setText(stationStats);
}

void MainWindow::onThreadStatusChanged(const QString& threadName, const QString& status)
{
    Logger::instance().logThreadActivity(threadName, status);
}

void MainWindow::updateThreadList()
{
    if (!m_threadManager) return;

    QStringList activeThreads = m_threadManager->getActiveThreads();
    QString threadInfo = QString("🔄 Hilos activos: %1 | Lista: %2")
                             .arg(activeThreads.size())
                             .arg(activeThreads.join(", "));

    ui->threadsLabel->setText(threadInfo);

    m_threadManager->monitorThreads();
}

void MainWindow::produceProducts()
{
    if (!m_controller || m_isPaused) return;

    QList<Buffer*> buffers = m_controller->getBuffers();
    if (buffers.isEmpty()) return;

    if (!buffers[0]->isFull()) {
        QMap<int, int> times;
        times[1] = 5;
        times[2] = 4;
        times[3] = 3;
        times[4] = 4;
        times[5] = 3;

        Product* newProduct = new Product(++m_productCounter, "Electrodoméstico", times);
        m_products.append(newProduct);

        m_controller->addProduct(newProduct);

        // AGREGAR A LA ANIMACIÓN
        if (m_animationManager) {
            m_animationManager->addProduct(newProduct, 0);
        }

        Logger::instance().log(QString("⚙ Producto #%1 generado automáticamente")
                                   .arg(m_productCounter), LOG_INFO);
    } else {
        Logger::instance().log("⚠ Buffer inicial lleno - Esperando espacio", LOG_WARNING);
    }
}

void MainWindow::setupSimulation()
{
    cleanupSimulation();

    m_productCounter = 0;

    // Crear controller principal
    m_controller = new ProductionController(this);

    // Crear product tracker
    m_productTracker = new ProductTracker(this);
    connect(m_productTracker, &ProductTracker::productMoved,
            this, [this](Product* product, int from, int to) {
                if (m_animationManager) {
                    m_animationManager->moveProduct(product, from, to);
                }
            });

    // Crear thread manager
    m_threadManager = new ThreadManager(this);
    connect(m_threadManager, &ThreadManager::threadStatusChanged,
            this, &MainWindow::onThreadStatusChanged);

    // Crear hilos de mantenimiento
    m_cleanThread = new GeneralCleanThread(180, this);
    m_logsThread = new GeneralLogsThread(this);
    m_statsThread = new GeneralStatsThread(this);

    // Llenar buffer inicial con productos
    for (int i = 0; i < 3; ++i) {
        QMap<int, int> times;
        times[1] = 5;
        times[2] = 4;
        times[3] = 3;
        times[4] = 4;
        times[5] = 3;

        Product* product = new Product(++m_productCounter, "Electrodoméstico", times);
        m_products.append(product);
        m_controller->addProduct(product);

        // REGISTRAR Y AGREGAR A LA ANIMACIÓN
        if (m_productTracker) {
            m_productTracker->registerProduct(product, 0);
        }
        if (m_animationManager) {
            m_animationManager->addProduct(product, 0);
        }
    }

    Logger::instance().log("Simulación configurada: 5 estaciones, 6 buffers, 3 hilos mantenimiento",
                           LOG_SUCCESS);
    Logger::instance().log("Buffer inicial cargado con 3 productos", LOG_INFO);
}

void MainWindow::cleanupSimulation()
{
    if (m_productionTimer) {
        m_productionTimer->stop();
    }

    if (m_threadMonitorTimer) {
        m_threadMonitorTimer->stop();
    }

    // Detener el controller primero (esto detiene las estaciones)
    if (m_controller) {
        m_controller->stopProduction();
    }

    // Esperar un poco para que las estaciones terminen sus operaciones
    QThread::msleep(500);

    // Detener hilos de mantenimiento
    if (m_cleanThread) {
        m_cleanThread->stop();
        if (!m_cleanThread->wait(3000)) {
            qWarning() << "CleanThread no se detuvo a tiempo, terminando forzadamente";
            m_cleanThread->terminate();
            m_cleanThread->wait();
        }
        delete m_cleanThread;
        m_cleanThread = nullptr;
    }

    if (m_logsThread) {
        m_logsThread->stop();
        if (!m_logsThread->wait(3000)) {
            qWarning() << "LogsThread no se detuvo a tiempo, terminando forzadamente";
            m_logsThread->terminate();
            m_logsThread->wait();
        }
        delete m_logsThread;
        m_logsThread = nullptr;
    }

    if (m_statsThread) {
        m_statsThread->stop();
        if (!m_statsThread->wait(3000)) {
            qWarning() << "StatsThread no se detuvo a tiempo, terminando forzadamente";
            m_statsThread->terminate();
            m_statsThread->wait();
        }
        delete m_statsThread;
        m_statsThread = nullptr;
    }

    // Limpiar thread manager
    if (m_threadManager) {
        m_threadManager->stopThreads();
        delete m_threadManager;
        m_threadManager = nullptr;
    }

    // Limpiar controller (esto eliminará las estaciones)
    if (m_controller) {
        delete m_controller;
        m_controller = nullptr;
    }

    // Limpiar productos
    qDeleteAll(m_products);
    m_products.clear();

    // Limpiar product tracker
    if (m_productTracker) {
        delete m_productTracker;
        m_productTracker = nullptr;
    }

    Logger::instance().log("Limpieza de simulación completada", LOG_INFO);
}

void MainWindow::saveState()
{
    if (!m_controller) return;

    QList<int> bufferCounts;
    for (Buffer* buffer : m_controller->getBuffers()) {
        bufferCounts.append(buffer->count());
    }

    QList<int> stationProcessed;
    for (Station* station : m_controller->getStations()) {
        stationProcessed.append(station->getProcessedCount());
    }

    QJsonObject state = DataPersistence::createSimulationState(
        m_productCounter, bufferCounts, stationProcessed);

    if (DataPersistence::saveToFile("simulation_state.json", state)) {
        Logger::instance().log("Estado guardado en simulation_state.json", LOG_SUCCESS);
    } else {
        Logger::instance().log("Error al guardar el estado", LOG_ERROR);
    }
}

void MainWindow::loadState()
{
    QJsonObject state = DataPersistence::loadFromFile("simulation_state.json");

    if (state.isEmpty()) {
        Logger::instance().log("No se pudo cargar el estado", LOG_ERROR);
        return;
    }

    QList<int> bufferCounts;
    QList<int> stationProcessed;

    DataPersistence::restoreSimulationState(state, m_productCounter,
                                            bufferCounts, stationProcessed);

    Logger::instance().log(QString("Estado cargado: %1 productos creados").arg(m_productCounter),
                           LOG_SUCCESS);
}
