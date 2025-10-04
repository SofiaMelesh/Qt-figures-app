#include "Canvas.h"

void Canvas::mousePressEvent(QMouseEvent* event) {
    for (auto it = shapes.rbegin(); it != shapes.rend(); ++it) {
        if ((*it)->contains(event->pos())) {
            activeShape = *it;
            offset = event->pos() - activeShape->boundingRect().topLeft();
            shapes.removeOne(activeShape);
            shapes.push_back(activeShape);  // Перемещаем активный объект наверх
            update();
            break;
        }
    }
}

void Canvas::mouseMoveEvent(QMouseEvent* event) {
    if (activeShape) {
        activeShape->setPosition(event->pos() - offset);
        update();
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent* event) {
    activeShape = nullptr;
}

void Canvas::addShape(Shape* shape) {
    shapes.push_back(shape);
    update();
}

void Canvas::removeShape(Shape* shape) {
    shapes.removeOne(shape);
    delete shape;
    update();
}

void Canvas::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    for (Shape* shape : shapes) {
        shape->draw(painter);
    }
}