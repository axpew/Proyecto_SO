#include "animationscene.h"
#include <QPainter>
#include <QPainterPath>
#include <QFont>
#include <QtMath>
#include <QRandomGenerator>

AnimationScene::AnimationScene(QWidget *parent)
    : QWidget(parent), m_timerId(0), m_conveyorOffset(0.0f), m_isAnimating(false)
{
    setMinimumSize(1500, 280);
    setupStations();
    setupBuffers();
}

void AnimationScene::setupStations()
{
    // Estación 1: Ensamblaje
    StationVisual station1;
    station1.position = QPoint(200, 140);
    station1.name = "Ensamblaje";
    station1.icon = "🔧";
    station1.color = QColor(76, 175, 80);
    station1.isProcessing = false;
    station1.progress = 0;
    station1.stationId = 1;
    m_stations[1] = station1;

    // Estación 2: Inspección
    StationVisual station2;
    station2.position = QPoint(450, 140);
    station2.name = "Inspección";
    station2.icon = "🔍";
    station2.color = QColor(33, 150, 243);
    station2.isProcessing = false;
    station2.progress = 0;
    station2.stationId = 2;
    m_stations[2] = station2;

    // Estación 3: Pintado
    StationVisual station3;
    station3.position = QPoint(700, 140);
    station3.name = "Pintado";
    station3.icon = "🎨";
    station3.color = QColor(156, 39, 176);
    station3.isProcessing = false;
    station3.progress = 0;
    station3.stationId = 3;
    m_stations[3] = station3;

    // Estación 4: Pruebas
    StationVisual station4;
    station4.position = QPoint(950, 140);
    station4.name = "Pruebas";
    station4.icon = "⚡";
    station4.color = QColor(255, 152, 0);
    station4.isProcessing = false;
    station4.progress = 0;
    station4.stationId = 4;
    m_stations[4] = station4;

    // Estación 5: Empaquetado
    StationVisual station5;
    station5.position = QPoint(1200, 140);
    station5.name = "Empaquetado";
    station5.icon = "📦";
    station5.color = QColor(244, 67, 54);
    station5.isProcessing = false;
    station5.progress = 0;
    station5.stationId = 5;
    m_stations[5] = station5;
}

void AnimationScene::setupBuffers()
{
    BufferVisual buffer1;
    buffer1.position = QPoint(50, 140);
    buffer1.count = 0;
    buffer1.capacity = 10;
    buffer1.bufferId = 1;
    m_buffers[1] = buffer1;

    BufferVisual buffer2;
    buffer2.position = QPoint(325, 140);
    buffer2.count = 0;
    buffer2.capacity = 8;
    buffer2.bufferId = 2;
    m_buffers[2] = buffer2;

    BufferVisual buffer3;
    buffer3.position = QPoint(575, 140);
    buffer3.count = 0;
    buffer3.capacity = 8;
    buffer3.bufferId = 3;
    m_buffers[3] = buffer3;

    BufferVisual buffer4;
    buffer4.position = QPoint(825, 140);
    buffer4.count = 0;
    buffer4.capacity = 8;
    buffer4.bufferId = 4;
    m_buffers[4] = buffer4;

    BufferVisual buffer5;
    buffer5.position = QPoint(1075, 140);
    buffer5.count = 0;
    buffer5.capacity = 8;
    buffer5.bufferId = 5;
    m_buffers[5] = buffer5;

    BufferVisual buffer6;
    buffer6.position = QPoint(1350, 140);
    buffer6.count = 0;
    buffer6.capacity = 15;
    buffer6.bufferId = 6;
    m_buffers[6] = buffer6;
}

void AnimationScene::startAnimation()
{
    if (!m_isAnimating) {
        m_timerId = startTimer(16); // 60 FPS
        m_isAnimating = true;
    }
}

void AnimationScene::stopAnimation()
{
    if (m_isAnimating) {
        killTimer(m_timerId);
        m_isAnimating = false;
    }
}

void AnimationScene::addProduct(Product* product)
{
    if (!product) return;

    ProductVisual pv;
    pv.product = product;
    pv.currentPos = QPointF(50, 140);
    pv.targetPos = QPointF(50, 140);
    pv.currentStation = 0;
    pv.targetStation = 0;
    pv.isMoving = false;
    pv.animationProgress = 0.0f;
    pv.color = QColor(76, 175, 80);

    m_products[product] = pv;
    update();
}

void AnimationScene::moveProductToStation(Product* product, int targetStation)
{
    if (!m_products.contains(product) || targetStation < 0 || targetStation > 6) return;

    ProductVisual& pv = m_products[product];
    pv.targetStation = targetStation;
    pv.isMoving = true;
    pv.animationProgress = 0.0f;

    // Determinar posición objetivo
    if (targetStation == 0) {
        pv.targetPos = QPointF(50, 140);
    } else if (targetStation >= 1 && targetStation <= 5) {
        pv.targetPos = QPointF(m_stations[targetStation].position);
    } else if (targetStation == 6) {
        pv.targetPos = QPointF(1350, 140);
    }
}

void AnimationScene::removeProduct(Product* product)
{
    m_products.remove(product);
    update();
}

void AnimationScene::updateStationStatus(int stationId, bool processing, int progress)
{
    if (m_stations.contains(stationId)) {
        m_stations[stationId].isProcessing = processing;
        m_stations[stationId].progress = progress;

        if (processing && progress > 0) {
            generateParticles(QPointF(m_stations[stationId].position), m_stations[stationId].color);
        }
        update();
    }
}

void AnimationScene::updateBufferCount(int bufferId, int count)
{
    if (m_buffers.contains(bufferId)) {
        m_buffers[bufferId].count = count;
        update();
    }
}

void AnimationScene::timerEvent(QTimerEvent *event)
{
    Q_UNUSED(event);

    // Actualizar offset de cinta transportadora
    m_conveyorOffset += 2.0f;
    if (m_conveyorOffset > 20.0f) {
        m_conveyorOffset = 0.0f;
    }

    // Actualizar animaciones de productos
    updateProductAnimations();

    // Actualizar partículas
    for (int i = m_particles.size() - 1; i >= 0; --i) {
        m_particles[i].life -= 0.02f;
        m_particles[i].position += m_particles[i].velocity;
        m_particles[i].velocity.ry() += 0.1f; // Gravedad

        if (m_particles[i].life <= 0.0f) {
            m_particles.removeAt(i);
        }
    }

    update();
}

void AnimationScene::updateProductAnimations()
{
    for (auto it = m_products.begin(); it != m_products.end(); ++it) {
        ProductVisual& pv = it.value();

        if (pv.isMoving) {
            pv.animationProgress += 0.02f;

            if (pv.animationProgress >= 1.0f) {
                pv.animationProgress = 1.0f;
                pv.isMoving = false;
                pv.currentStation = pv.targetStation;
                pv.currentPos = pv.targetPos;
            } else {
                // Interpolación suave - ELIMINAR LA VARIABLE smoothT
                // float t = pv.animationProgress;
                // float smoothT = t * t * (3.0f - 2.0f * t); // Smoothstep

                // Interpolación lineal simple
                pv.currentPos.setX(pv.currentPos.x() + (pv.targetPos.x() - pv.currentPos.x()) * 0.1f);
                pv.currentPos.setY(pv.currentPos.y() + (pv.targetPos.y() - pv.currentPos.y()) * 0.1f);
            }
        }
    }
}

void AnimationScene::generateParticles(const QPointF& position, const QColor& color)
{
    for (int i = 0; i < 5; ++i) {
        Particle p;
        p.position = position;

        float angle = QRandomGenerator::global()->bounded(360) * M_PI / 180.0f;
        float speed = QRandomGenerator::global()->bounded(100) / 100.0f + 0.5f;

        p.velocity = QPointF(qCos(angle) * speed, qSin(angle) * speed - 2.0f);
        p.color = color;
        p.life = 1.0f;
        p.size = QRandomGenerator::global()->bounded(5) + 3.0f;

        m_particles.append(p);
    }
}

void AnimationScene::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBackground(painter);
    drawConveyorBelts(painter);
    drawConnections(painter);
    drawBuffers(painter);
    drawStations(painter);
    drawProducts(painter);
    drawParticles(painter);
}

void AnimationScene::drawBackground(QPainter& painter)
{
    QLinearGradient gradient(0, 0, 0, height());
    gradient.setColorAt(0, QColor(227, 242, 253));
    gradient.setColorAt(1, QColor(187, 222, 251));
    painter.fillRect(rect(), gradient);

    // Grid de fondo
    painter.setPen(QPen(QColor(200, 200, 200, 50), 1));
    for (int x = 0; x < width(); x += 50) {
        painter.drawLine(x, 0, x, height());
    }
    for (int y = 0; y < height(); y += 50) {
        painter.drawLine(0, y, width(), y);
    }
}

void AnimationScene::drawConveyorBelts(QPainter& painter)
{
    // Dibujar cintas transportadoras animadas
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(100, 100, 100, 150));

    QRectF conveyorRect(30, 160, width() - 60, 10);
    painter.drawRoundedRect(conveyorRect, 5, 5);

    // Líneas animadas de la cinta
    painter.setPen(QPen(QColor(80, 80, 80), 2, Qt::DashLine));
    painter.setBrush(Qt::NoBrush);

    QPen dashPen(QColor(80, 80, 80), 2);
    dashPen.setDashPattern(QVector<qreal>() << 10 << 10);
    dashPen.setDashOffset(m_conveyorOffset);
    painter.setPen(dashPen);

    painter.drawLine(QPointF(30, 165), QPointF(width() - 30, 165));
}

void AnimationScene::drawConnections(QPainter& painter)
{
    painter.setPen(QPen(QColor(100, 100, 100, 100), 2, Qt::DotLine));

    // Dibujar líneas de conexión entre estaciones
    for (int i = 1; i < 5; ++i) {
        QPoint start = m_stations[i].position;
        QPoint end = m_stations[i + 1].position;

        painter.drawLine(start.x() + 50, start.y(), end.x() - 50, end.y());
    }
}

void AnimationScene::drawStations(QPainter& painter)
{
    QFont iconFont("Segoe UI Emoji", 32);
    QFont textFont("Arial", 9, QFont::Bold);

    for (const StationVisual& station : m_stations) {
        QPoint pos = station.position;

        // Sombra
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0, 0, 0, 30));
        painter.drawEllipse(pos.x() - 48, pos.y() - 43, 96, 96);

        // Círculo de la estación con gradiente
        QRadialGradient gradient(pos, 45);
        if (station.isProcessing) {
            gradient.setColorAt(0, station.color.lighter(120));
            gradient.setColorAt(1, station.color);

            // Efecto de brillo pulsante
            painter.setPen(QPen(station.color.lighter(150), 4));
        } else {
            gradient.setColorAt(0, station.color.lighter(110));
            gradient.setColorAt(1, station.color.darker(110));
            painter.setPen(QPen(QColor(0, 0, 0, 100), 2));
        }

        painter.setBrush(gradient);
        painter.drawEllipse(pos, 45, 45);

        // Icono
        painter.setFont(iconFont);
        painter.setPen(Qt::white);
        painter.drawText(QRect(pos.x() - 45, pos.y() - 45, 90, 90),
                         Qt::AlignCenter, station.icon);

        // Nombre de la estación
        painter.setFont(textFont);
        painter.setPen(QColor(33, 33, 33));
        painter.drawText(QRect(pos.x() - 60, pos.y() + 55, 120, 20),
                         Qt::AlignCenter, station.name);

        // Barra de progreso
        if (station.isProcessing && station.progress > 0) {
            QRectF progressBg(pos.x() - 40, pos.y() + 75, 80, 8);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(200, 200, 200));
            painter.drawRoundedRect(progressBg, 4, 4);

            QRectF progressBar(pos.x() - 40, pos.y() + 75,
                               80 * station.progress / 100.0, 8);
            painter.setBrush(station.color);
            painter.drawRoundedRect(progressBar, 4, 4);

            // Texto de progreso
            painter.setPen(QColor(33, 33, 33));
            QFont smallFont("Arial", 7);
            painter.setFont(smallFont);
            painter.drawText(QRect(pos.x() - 40, pos.y() + 85, 80, 15),
                             Qt::AlignCenter, QString("%1%").arg(station.progress));
        }
    }
}

void AnimationScene::drawBuffers(QPainter& painter)
{
    QFont textFont("Arial", 8, QFont::Bold);

    for (const BufferVisual& buffer : m_buffers) {
        QPoint pos = buffer.position;

        // Contenedor del buffer
        painter.setPen(QPen(QColor(100, 100, 100), 2));
        painter.setBrush(QColor(255, 255, 255, 200));
        painter.drawRoundedRect(pos.x() - 25, pos.y() - 60, 50, 40, 5, 5);

        // Indicador de nivel
        float fillRatio = (float)buffer.count / buffer.capacity;
        QColor fillColor;
        if (fillRatio < 0.5) {
            fillColor = QColor(76, 175, 80);
        } else if (fillRatio < 0.8) {
            fillColor = QColor(255, 152, 0);
        } else {
            fillColor = QColor(244, 67, 54);
        }

        int fillHeight = 30 * fillRatio;
        painter.setPen(Qt::NoPen);
        painter.setBrush(fillColor);
        painter.drawRoundedRect(pos.x() - 20, pos.y() - 55 + (30 - fillHeight),
                                40, fillHeight, 3, 3);

        // Texto del contador
        painter.setFont(textFont);
        painter.setPen(Qt::black);
        painter.drawText(QRect(pos.x() - 25, pos.y() - 15, 50, 15),
                         Qt::AlignCenter,
                         QString("%1/%2").arg(buffer.count).arg(buffer.capacity));
    }
}

void AnimationScene::drawProducts(QPainter& painter)
{
    QFont iconFont("Segoe UI Emoji", 20);

    for (const ProductVisual& pv : m_products) {
        QPointF pos = pv.currentPos;

        // Sombra
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(0, 0, 0, 50));
        painter.drawEllipse(pos.x() - 18, pos.y() - 13, 36, 36);

        // Círculo del producto con gradiente
        QRadialGradient gradient(pos, 15);
        gradient.setColorAt(0, pv.color.lighter(130));
        gradient.setColorAt(1, pv.color);

        painter.setBrush(gradient);
        painter.setPen(QPen(Qt::white, 2));
        painter.drawEllipse(pos, 15, 15);

        // Icono del producto según su estado
        QString icon = "📦";
        if (pv.product) {
            switch (pv.product->getCurrentState()) {
            case STATE_RAW: icon = "🔲"; break;
            case STATE_ASSEMBLED: icon = "🔧"; break;
            case STATE_TESTED: icon = "✓"; break;
            case STATE_PAINTED: icon = "🎨"; break;
            case STATE_PACKAGED: icon = "📦"; break;
            case STATE_FINISHED: icon = "✅"; break;
            }
        }

        painter.setFont(iconFont);
        painter.setPen(Qt::white);
        painter.drawText(QRect(pos.x() - 15, pos.y() - 15, 30, 30),
                         Qt::AlignCenter, icon);
    }
}

void AnimationScene::drawParticles(QPainter& painter)
{
    painter.setPen(Qt::NoPen);

    for (const Particle& particle : m_particles) {
        QColor color = particle.color;
        color.setAlphaF(particle.life);
        painter.setBrush(color);

        painter.drawEllipse(particle.position,
                            particle.size * particle.life,
                            particle.size * particle.life);
    }
}
