#include "productwidget.h"
#include <QVBoxLayout>

ProductWidget::ProductWidget(Product* product, QWidget *parent)
    : QWidget(parent), m_product(product), m_currentStation(0)
{
    setFixedSize(60, 60);
    setAttribute(Qt::WA_TranslucentBackground, false);

    m_label = new QLabel(this);
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setStyleSheet(
        "QLabel {"
        "   background-color: #4CAF50;"
        "   border: 3px solid #2E7D32;"
        "   border-radius: 30px;"
        "   color: white;"
        "   font-size: 24px;"
        "   font-weight: bold;"
        "}"
        );
    m_label->setText(getProductIcon());
    m_label->setFixedSize(60, 60);

    m_animation = new QPropertyAnimation(this, "geometry");
    m_animation->setEasingCurve(QEasingCurve::InOutQuad);

    connect(m_animation, &QPropertyAnimation::finished, this, &ProductWidget::animationFinished);
}

QString ProductWidget::getProductIcon() const
{
    if (!m_product) return "📦";

    switch (m_product->getCurrentState()) {
    case STATE_RAW: return "🔲";
    case STATE_ASSEMBLED: return "🔧";
    case STATE_TESTED: return "✓";
    case STATE_PAINTED: return "🎨";
    case STATE_PACKAGED: return "📦";
    case STATE_FINISHED: return "✅";
    default: return "📦";
    }
}

void ProductWidget::animateToPosition(const QPoint& target, int duration)
{
    m_animation->setDuration(duration);
    m_animation->setStartValue(geometry());
    m_animation->setEndValue(QRect(target, size()));
    m_animation->start();

    // Actualizar el icono según el estado actual
    m_label->setText(getProductIcon());
}

void ProductWidget::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
}
