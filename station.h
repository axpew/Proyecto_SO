#ifndef STATION_H
#define STATION_H

#include "buffer.h"
#include "product.h"
#include <QThread>
#include <QDebug>

class Station : public QThread {
    Q_OBJECT

public:

    explicit Station(int stationId, Buffer *inputBuffer, Buffer *outputBuffer, QObject *parent = nullptr);
    ~Station();

    //Método público para solicitar la detención del hilo de forma segura
    void stop();

protected:
    // El método run() contiene el bucle principal del hilo. Es ejecutado por QThread.
    void run() override;

signals:
    // Señal emitida para notificar a la UI un cambio de estado (ej: Ocupado, Bloqueado) y el progreso.
    // Parámetros: ID de la estación, nuevo estado (QString), porcentaje de progreso (0-100).
    void statusChanged(int stationId, const QString &status, int progress);

    // Señal emitida para enviar un mensaje de texto al log de la aplicación.
    void logMessage(const QString &message);

private:
    // Métodos de lógica interna llamados desde run()
    void processCurrentProduct();
    void tryToStartProcessing();
    void moveToOutputBuffer();

    // --- Miembros de la clase ---
    int m_id;
    Buffer *m_inputBuffer;
    Buffer *m_outputBuffer;

    Component *m_currentProduct = nullptr;
    int m_timeRemaining = 0;
    int m_totalProcessingTime = 0; // Para calcular el porcentaje de progreso
    bool m_isBusy = false;

    // Flag volátil para controlar el bucle del hilo de forma segura entre hilos
    volatile bool m_running = true;
};

#endif // STATION_H
