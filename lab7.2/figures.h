#pragma once
#include <QPainter>
#include <QRect>
#include <QPoint>

class Shape {
public:
    virtual ~Shape() = default;

    virtual void draw(QPainter& painter) = 0;
    virtual bool contains(const QPoint& point) = 0;
    virtual void setPosition(const QPoint& position) = 0;

    virtual QRect boundingRect() const = 0;

protected:
    QPoint position;
};

class Rectangle : public Shape {
public:
    Rectangle(const QRect& rect) : rect(rect) {}

    void draw(QPainter& painter) override {
        painter.drawRect(rect);
    }

    bool contains(const QPoint& point) override {
        return rect.contains(point);
    }

    void setPosition(const QPoint& position) override {
        rect.moveTo(position);
    }

    QRect boundingRect() const override {
        return rect;
    }

private:
    QRect rect;
};

class Triangle : public Shape {
public:
    Triangle(const QPolygon& polygon) : polygon(polygon) {}

    void draw(QPainter& painter) override {
        painter.drawPolygon(polygon);
    }

    bool contains(const QPoint& point) override {
        return polygon.containsPoint(point, Qt::WindingFill);
    }

    void setPosition(const QPoint& position) override {
        polygon.translate(position - polygon.boundingRect().topLeft());
    }

    QRect boundingRect() const override {
        return polygon.boundingRect();
    }

private:
    QPolygon polygon;
};

class Ellipse : public Shape {
public:
    Ellipse(const QRect& rect) : rect(rect) {}

    void draw(QPainter& painter) override {
        painter.drawEllipse(rect);
    }

    bool contains(const QPoint& point) override {
        return rect.contains(point);
    }

    void setPosition(const QPoint& position) override {
        rect.moveTo(position);
    }

    QRect boundingRect() const override {
        return rect;
    }

private:
    QRect rect;
};