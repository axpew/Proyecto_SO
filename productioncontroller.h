#ifndef PRODUCTIONCONTROLLER_H
#define PRODUCTIONCONTROLLER_H

#include <QObject>
#include <QList>
#include "station.h"
#include "buffer.h"
#include "product.h"
#include "pipemanager.h"

class ProductionController : public QObject
{
    Q_OBJECT

public:
    explicit ProductionController(QObject *parent = nullptr);
    ~ProductionController();

    void startProduction();
    void stopProduction();
    void pauseProduction();
    void resumeProduction();

    QList<Station*> getStations() const { return m_stations; }
    QList<Buffer*> getBuffers() const { return m_buffers; }

    void addProduct(Product* product);

signals:
    void productionStarted();
    void productionStopped();
    void stationCreated(int stationId, const QString& name);
    void bufferCreated(int bufferId, int capacity);
    void bufferUpdated(int bufferId);


private:
    void setupStations();
    void setupBuffers();
    void setupPipes();
    void connectStationsToBuffers();


    QList<Station*> m_stations;
    QList<Buffer*> m_buffers;
    QList<Product*> m_productsInProcess;
    PipeManager* m_pipeManager;
    bool m_isRunning;
};

#endif // PRODUCTIONCONTROLLER_H
