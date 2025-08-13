
#include "custominputhandler.h"

#include <QtDataVisualization/Q3DCamera>
#include <QtCore/qmath.h>

static const float rotationSpeed      = 200.0f;

CustomInputHandler::CustomInputHandler(QObject *parent) :
    Q3DInputHandler(parent),
    m_mousePressed(false)
{

}

void CustomInputHandler::mousePressEvent(QMouseEvent *event, const QPoint &mousePos)
{
    if (Qt::LeftButton == event->button()) {
        m_mousePressed = true;
    }
    else if (Qt::MiddleButton == event->button()) {
        m_mousePressed = true;
        setInputPosition(QPoint(0,0));
    }
    else if (Qt::RightButton == event->button()) {
        setInputPosition(mousePos);
    }

    Q3DInputHandler::mousePressEvent(event, mousePos);
}

//! [1]


void CustomInputHandler::mouseMoveEvent(QMouseEvent *event, const QPoint &mousePos)
{
    if (m_mousePressed) {

        float xRotation = scene()->activeCamera()->xRotation();
        float yRotation = scene()->activeCamera()->yRotation();
        float mouseMoveX = float(inputPosition().x() - mousePos.x())
                / (scene()->viewport().width() / rotationSpeed);
        float mouseMoveY = float(inputPosition().y() - mousePos.y())
                / (scene()->viewport().height() / rotationSpeed);

        // Apply to rotations
        xRotation -= mouseMoveX;
        yRotation -= mouseMoveY;

        scene()->activeCamera()->setXRotation(xRotation);
        scene()->activeCamera()->setYRotation(yRotation);

        setPreviousInputPos(inputPosition());
        setInputPosition(mousePos);
    }
}

void CustomInputHandler::mouseReleaseEvent(QMouseEvent *event, const QPoint &mousePos)
{
    Q3DInputHandler::mouseReleaseEvent(event, mousePos);
    m_mousePressed = false;
}

