/****************************************************************************
**
** Copyright (C) 2016 The Qt Company Ltd.
** Contact: https://www.qt.io/licensing/
**
** This file is part of the Qt Data Visualization module of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:GPL$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** GNU General Public License Usage
** Alternatively, this file may be used under the terms of the GNU
** General Public License version 3 or (at your option) any later version
** approved by the KDE Free Qt Foundation. The licenses are as published by
** the Free Software Foundation and appearing in the file LICENSE.GPL3
** included in the packaging of this file. Please review the following
** information to ensure the GNU General Public License requirements will
** be met: https://www.gnu.org/licenses/gpl-3.0.html.
**
** $QT_END_LICENSE$
**
****************************************************************************/

#include "surfacegraph2.h"
#include "gradient.h"
#include "renderarea.h"

#include <QtDataVisualization/QValue3DAxis>
#include <QtDataVisualization/Q3DTheme>
#include <QtDataVisualization/Q3DScatter>
#include <QtGui/QImage>
#include <QtCore/qmath.h>

const int sampleCountX = 50;
const int sampleCountZ = 50;
const float sampleMin = -8.0f;
const float sampleMax = 8.0f;

const char format[] = "%.2f";

SurfaceGraph2::SurfaceGraph2(Q3DSurface *surface)
    : m_graph(surface),
      m_fontSize(40),
      m_xAxis(new QValue3DAxis),
      m_yAxis(new QValue3DAxis),
      m_zAxis(new QValue3DAxis),
      m_minX(0),
      m_minY(0),
      m_minZ(0),
      m_maxX(0),
      m_maxY(0),
      m_maxZ(0)
      //m_inputHandler(new Q3DInputHandler)
{
    m_graph->setAxisX(m_xAxis);
    m_graph->setAxisY(m_yAxis);
    m_graph->setAxisZ(m_zAxis);

    m_graph->activeTheme()->setFont(QFont("Times New Roman", m_fontSize));


    m_graph->axisX()->setTitleVisible(true);
    m_graph->axisY()->setTitleVisible(true);
    m_graph->axisZ()->setTitleVisible(true);

    m_graph->axisX()->setTitle("x-axis");
    m_graph->axisY()->setTitle("y-axis");
    m_graph->axisZ()->setTitle("z-axis");

    //! [0]
    m_sqrtSinProxy = new QSurfaceDataProxy();
    m_sqrtSinSeries = new QSurface3DSeries(m_sqrtSinProxy);
    //! [0]
    fillSqrtSinProxy();

    /* Issues with Q3DSurface camera (limiting from -90 to 90 degree) */
    Q3DScatter *scatter = new Q3DScatter();
    Q3DCamera *cameraFromQ3DSurface = m_graph->scene()->activeCamera();
    m_graph->scene()->setActiveCamera(scatter->scene()->activeCamera());
    scatter->scene()->setActiveCamera(cameraFromQ3DSurface);
    delete scatter;


    Q3DCamera *camera = m_graph->scene()->activeCamera();
    m_defaultAngleX = camera->xRotation();
    m_defaultAngleY = camera->yRotation();
    m_defaultZoom = camera->zoomLevel();
    m_defaultTarget = camera->target();

    m_animationCameraX.setTargetObject(camera);
    m_animationCameraY.setTargetObject(camera);
    m_animationCameraZoom.setTargetObject(camera);
    m_animationCameraTarget.setTargetObject(camera);

    m_animationCameraX.setPropertyName("xRotation");
    m_animationCameraY.setPropertyName("yRotation");
    m_animationCameraZoom.setPropertyName("zoomLevel");
    m_animationCameraTarget.setPropertyName("target");

    int duration = 700;
    m_animationCameraX.setDuration(duration);
    m_animationCameraY.setDuration(duration);
    m_animationCameraZoom.setDuration(duration);
    m_animationCameraTarget.setDuration(duration);

    // The zoom always first zooms out above the graph and then zooms in
    qreal zoomOutFraction = 0.3;
    m_animationCameraX.setKeyValueAt(zoomOutFraction, QVariant::fromValue(0.0f));
    m_animationCameraY.setKeyValueAt(zoomOutFraction, QVariant::fromValue(60.0f));
    m_animationCameraZoom.setKeyValueAt(zoomOutFraction, QVariant::fromValue(50.0f));
    m_animationCameraTarget.setKeyValueAt(zoomOutFraction,
                                          QVariant::fromValue(QVector3D(0.0f, 0.0f, 0.0f)));

    m_graph->activeTheme()->setLightStrength(0.0);
    m_graph->activeTheme()->setAmbientLightStrength( 1 );
    m_graph->activeTheme()->setLightColor(Qt::white);


    m_graph->scene()->activeCamera()->setZoomLevel(90);



    m_inputHandler = new CustomInputHandler(m_graph);

    m_graph->setActiveInputHandler(m_inputHandler);

    makeGradients();

}

SurfaceGraph2::~SurfaceGraph2()
{
    delete m_graph;
}

//! [1]
void SurfaceGraph2::fillSqrtSinProxy()
{
    float stepX = (sampleMax - sampleMin) / float(sampleCountX - 1);
    float stepZ = (sampleMax - sampleMin) / float(sampleCountZ - 1);

    QSurfaceDataArray *dataArray = new QSurfaceDataArray;
    dataArray->reserve(sampleCountZ);
    for (int i = 0 ; i < sampleCountZ ; i++) {
        QSurfaceDataRow *newRow = new QSurfaceDataRow(sampleCountX);
        // Keep values within range bounds, since just adding step can cause minor drift due
        // to the rounding errors.
        float z = qMin(sampleMax, (i * stepZ + sampleMin));
        int index = 0;
        for (int j = 0; j < sampleCountX; j++) {
            float x = qMin(sampleMax, (j * stepX + sampleMin));
            float R = qSqrt(z * z + x * x) + 0.01f;
            float y = (qSin(R) / R + 0.24f) * 1.61f;
            (*newRow)[index++].setPosition(QVector3D(x, y, z));

            if(m_minX > x) m_minX = x;
            if(m_minY > y) m_minY = y;
            if(m_minZ > z) m_minZ = z;
            if(m_maxX < x) m_maxX = x;
            if(m_maxY < y) m_maxY = y;
            if(m_maxZ < z) m_maxZ = z;
        }
        *dataArray << newRow;
    }

    m_sqrtSinProxy->resetArray(dataArray);



    qDebug() << "\nminX = " << m_minX
             << "\nminY = " << m_minY
             << "\nminZ = " << m_minZ
             << "\nmaxX = " << m_maxX
             << "\nmaxY = " << m_maxY
             << "\nmaxZ = " << m_maxZ;
}

void SurfaceGraph2::makeGradients()
{
    Gradients gradients;
    gradients.MakeGradients(QSize(0,0), QSize(10,10));

    m_gradientList.reserve(gradients.getSize());
    for(int i=0; i < gradients.getSize(); i++) {
        m_gradientList.append(gradients.getGradient(i));
    }
}

void SurfaceGraph2::enableSqrtSinModel(bool enable)
{
    if (enable) {
        //! [3]
        m_sqrtSinSeries->setDrawMode(QSurface3DSeries::DrawSurfaceAndWireframe);
        m_sqrtSinSeries->setFlatShadingEnabled(true);

        m_graph->axisX()->setLabelFormat(format);
        m_graph->axisZ()->setLabelFormat(format);
        m_graph->axisX()->setRange(m_minX, m_maxX);
        m_graph->axisY()->setRange(m_minY, m_maxY);
        m_graph->axisZ()->setRange(m_minZ, m_maxZ);
        m_graph->axisX()->setLabelAutoRotation(30);
        m_graph->axisY()->setLabelAutoRotation(90);
        m_graph->axisZ()->setLabelAutoRotation(30);

        m_graph->addSeries(m_sqrtSinSeries);
        //! [3]

        //! [8]
        // Reset range sliders for Sqrt&Sin
        m_rangeMinX = sampleMin;
        m_rangeMinZ = sampleMin;
        m_stepX = (sampleMax - sampleMin) / float(sampleCountX - 1);
        m_stepZ = (sampleMax - sampleMin) / float(sampleCountZ - 1);

    }
}

void SurfaceGraph2::toggleOrthographic()
{
    m_graph->setOrthoProjection(false);
    m_graph->axisX()->setLabelAutoRotation(30);
    m_graph->axisY()->setLabelAutoRotation(30);
    m_graph->axisZ()->setLabelAutoRotation(30);

    m_inputHandler->setRotationEnabled(true);
    m_graph->setActiveInputHandler(m_inputHandler);
}

void SurfaceGraph2::togglePerspective()
{
    m_graph->setOrthoProjection(true);
    m_graph->axisX()->setLabelAutoRotation(0);
    m_graph->axisY()->setLabelAutoRotation(0);
    m_graph->axisZ()->setLabelAutoRotation(0);

    m_graph->scene()->activeCamera()->cameraPreset();

    m_inputHandler->setRotationEnabled(false);
    m_graph->setActiveInputHandler(m_inputHandler);

    m_graph->scene()->activeCamera()->setCameraPreset(Q3DCamera::CameraPresetDirectlyAbove);

    m_graph->scene()->activeCamera()->setZoomLevel(65);
}

void SurfaceGraph2::setWireframeEnabled(bool enabled)
{
    if(enabled) m_graph->seriesList().at(0)->setDrawMode(QSurface3DSeries::DrawSurfaceAndWireframe);
    else m_graph->seriesList().at(0)->setDrawMode(QSurface3DSeries::DrawSurface);
}

void SurfaceGraph2::themeColorChanged(int row)
{
    m_graph->seriesList().at(0)->setBaseGradient(m_gradientList.at(row));
    m_graph->seriesList().at(0)->setColorStyle(Q3DTheme::ColorStyleRangeGradient);
}

void SurfaceGraph2::changeTheme(int theme)
{
    Q3DTheme *currentTheme = m_graph->activeTheme();

    currentTheme->setType(Q3DTheme::Theme(theme));

    emit backgroundEnabledChanged(currentTheme->isBackgroundEnabled());
    emit gridEnabledChanged(currentTheme->isGridEnabled());
    emit fontChanged(currentTheme->font());
    emit fontSizeChanged(currentTheme->font().pointSize());
    //emit themeColorChanged(m_gradientList->)

    setBackgroundEnabled(true);
    setGridEnabled(true);

    m_graph->activeTheme()->setLightStrength(0.0);
    m_graph->activeTheme()->setAmbientLightStrength(1.0);
    m_graph->activeTheme()->setLightColor(Qt::white);

}

void SurfaceGraph2::setXLabel(const QString &xs)
{
    m_graph->axisX()->setTitle(xs);
}

void SurfaceGraph2::setYLabel(const QString &ys)
{
    m_graph->axisY()->setTitle(ys);
}

void SurfaceGraph2::setZLabel(const QString &zs)
{
    m_graph->axisZ()->setTitle(zs);
}
//! [6]

void SurfaceGraph2::changeFont(const QFont &font)
{
    QFont newFont = font;
    m_graph->activeTheme()->setFont(newFont);
}

void SurfaceGraph2::changeFontSize(int fontSize)
{
    m_fontSize = fontSize;
    QFont font = m_graph->activeTheme()->font();
    font.setPointSize(m_fontSize);
    m_graph->activeTheme()->setFont(font);
}

void SurfaceGraph2::changeLabelRotation(int rotation)
{
    m_xAxis->setLabelAutoRotation(float(rotation));
    m_yAxis->setLabelAutoRotation(float(rotation));
    m_zAxis->setLabelAutoRotation(float(rotation));
}

void SurfaceGraph2::setXAxisFormat(bool enabled)
{
    if(enabled) m_graph->axisX()->setLabelFormat(format);
    else m_graph->axisX()->setLabelFormat("");
}

void SurfaceGraph2::setYAxisFormat(bool enabled)
{
    if(enabled) m_graph->axisY()->setLabelFormat(format);
    else m_graph->axisY()->setLabelFormat("");
}

void SurfaceGraph2::setZAxisFormat(bool enabled)
{
    if(enabled) m_graph->axisZ()->setLabelFormat(format);
    else m_graph->axisZ()->setLabelFormat("");
}

void SurfaceGraph2::setBackgroundEnabled(int enabled)
{
    m_graph->activeTheme()->setBackgroundEnabled(bool(enabled));
}

void SurfaceGraph2::setGridEnabled(int enabled)
{
    m_graph->activeTheme()->setGridEnabled(bool(enabled));
}

void SurfaceGraph2::setReversedEnabled(int enabled)
{
    m_graph->axisY()->setReversed(enabled);
}

void SurfaceGraph2::resetAnimation()
{
    m_animationCameraX.stop();
    m_animationCameraY.stop();
    m_animationCameraZoom.stop();
    m_animationCameraTarget.stop();

    Q3DCamera *camera = m_graph->scene()->activeCamera();
    float currentX = camera->xRotation();
    float currentY = camera->yRotation();
    float currentZoom = camera->zoomLevel();
    QVector3D currentTarget = camera->target();

    m_animationCameraX.setStartValue(QVariant::fromValue(currentX));
    m_animationCameraY.setStartValue(QVariant::fromValue(currentY));
    m_animationCameraZoom.setStartValue(QVariant::fromValue(currentZoom));
    m_animationCameraTarget.setStartValue(QVariant::fromValue(currentTarget));


    // return to the default view
    m_animationCameraX.setEndValue(QVariant::fromValue(m_defaultAngleX));
    m_animationCameraY.setEndValue(QVariant::fromValue(m_defaultAngleY));
    m_animationCameraZoom.setEndValue(QVariant::fromValue(m_defaultZoom));
    m_animationCameraTarget.setEndValue(QVariant::fromValue(m_defaultTarget));

    m_animationCameraX.start();
    m_animationCameraY.start();
    m_animationCameraZoom.start();
    m_animationCameraTarget.start();
}


