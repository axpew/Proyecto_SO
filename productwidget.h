#ifndef PRODUCTWIDGET_H
#define PRODUCTWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPainter>
#include "product.h"

class ProductWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ProductWidget(Product* product, QWidget *parent = nullptr);

    void animateToPosition(const QPoint& target, int duration = 2000);
    Product* getProduct() const { return m_product; }
    int getCurrentStation() const { return m_currentStation; }
    void setCurrentStation(int station) { m_currentStation = station; }

signals:
    void animationFinished();
    void arrivedAtStation(int stationId);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Product* m_product;
    QLabel* m_label;
    QPropertyAnimation* m_animation;
    int m_currentStation;
    QString getProductIcon() const;
};

#endif // PRODUCTWIDGET_H
