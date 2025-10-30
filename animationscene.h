#ifndef ANIMATIONSCENE_H
#define ANIMATIONSCENE_H

#include <QWidget>
#include <QTimer>
#include <QPainter>
#include <QMap>
#include <QList>
#include "product.h"

struct StationVisual {
    QPoint position;
    QString name;
    QString icon;
    QColor color;
    bool isProcessing;
    int progress;
    int stationId;
};

struct ProductVisual {
    Product* product;
    QPointF currentPos;
    QPointF targetPos;
    int currentStation;
    int targetStation;
    bool isMoving;
    float animationProgress;
    QColor color;
};

struct BufferVisual {
    QPoint position;
    int count;
    int capacity;
    int bufferId;
};

class AnimationScene : public QWidget
{
    Q_OBJECT

public:
    explicit AnimationScene(QWidget *parent = nullptr);

    void addProduct(Product* product);
    void updateStationStatus(int stationId, bool processing, int progress);
    void updateBufferCount(int bufferId, int count);
    void moveProductToStation(Product* product, int targetStation);
    void removeProduct(Product* product);

    void startAnimation();
    void stopAnimation();

protected:
    void paintEvent(QPaintEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

private:
    void setupStations();
    void setupBuffers();
    void drawBackground(QPainter& painter);
    void drawConveyorBelts(QPainter& painter);
    void drawStations(QPainter& painter);
    void drawBuffers(QPainter& painter);
    void drawProducts(QPainter& painter);
    void drawConnections(QPainter& painter);
    void drawParticles(QPainter& painter);
    void updateProductAnimations();
    void generateParticles(const QPointF& position, const QColor& color);

    QMap<int, StationVisual> m_stations;
    QMap<int, BufferVisual> m_buffers;
    QMap<Product*, ProductVisual> m_products;

    struct Particle {
        QPointF position;
        QPointF velocity;
        QColor color;
        float life;
        float size;
    };
    QList<Particle> m_particles;

    int m_timerId;
    float m_conveyorOffset;
    bool m_isAnimating;
};

#endif // ANIMATIONSCENE_H
