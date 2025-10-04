#include <QWidget>
#include <QVector>
#include <QMouseEvent>
#include <QPainter>
#include "figures.h"

class Canvas : public QWidget {
    Q_OBJECT

    QVector<Shape*> shapes;
    Shape* activeShape = nullptr;
    QPoint offset;

public:
    Canvas(QWidget* parent = nullptr) : QWidget(parent) {
        setMouseTracking(true);
    }

    void addShape(Shape* shape);
    void removeShape(Shape* shape);
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
};
