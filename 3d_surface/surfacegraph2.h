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

#ifndef SURFACEGRAPH2_H
#define SURFACEGRAPH2_H

#include <QtDataVisualization/Q3DSurface>
#include <QtDataVisualization/QSurfaceDataProxy>
#include <QtDataVisualization/QSurface3DSeries>
#include <QCategory3DAxis>
#include <QValue3DAxis>
#include <QPropertyAnimation>
#include <Q3DInputHandler>

#include "custominputhandler.h"

class SurfaceGraph2 : public QObject
{
    Q_OBJECT
public:
    explicit SurfaceGraph2(Q3DSurface *surface);
    ~SurfaceGraph2();

    void enableSqrtSinModel(bool enable);

    void toggleModeNone() { m_graph->setSelectionMode(QAbstract3DGraph::SelectionNone); }
    void toggleModeItem() { m_graph->setSelectionMode(QAbstract3DGraph::SelectionItem); }
    void toggleModeSliceRow() { m_graph->setSelectionMode(QAbstract3DGraph::SelectionItemAndRow
                                                          | QAbstract3DGraph::SelectionSlice); }
    void toggleModeSliceColumn() { m_graph->setSelectionMode(QAbstract3DGraph::SelectionItemAndColumn
                                                             | QAbstract3DGraph::SelectionSlice); }

    QList<QLinearGradient> m_gradientList;


Q_SIGNALS:
    void shadowQualityChanged(int quality);
    void backgroundEnabledChanged(bool enabled);
    void gridEnabledChanged(bool enabled);
    void fontChanged(const QFont &font);
    void fontSizeChanged(int size);

public Q_SLOTS:
    void changeTheme(int theme);
    void setXLabel(const QString &xs);
    void setYLabel(const QString &ys);
    void setZLabel(const QString &zs);
    void changeFont(const QFont &font);
    void changeFontSize(int fontSize);
    void changeLabelRotation(int rotation);
    void setXAxisFormat(bool enabled);
    void setYAxisFormat(bool enabled);
    void setZAxisFormat(bool enabled);
    void setGridEnabled(int enabled);
    void setReversedEnabled(int enabled);
    void setBackgroundEnabled(int enabled);
    void resetAnimation();
    void toggleOrthographic();
    void togglePerspective();
    void setWireframeEnabled(bool enabled);
    void themeColorChanged(int row);

private:
    Q3DSurface *m_graph;
    int m_fontSize;
    QSurfaceDataProxy *m_sqrtSinProxy;
    QSurface3DSeries *m_sqrtSinSeries;

    CustomInputHandler *m_inputHandler;

    QValue3DAxis *m_xAxis;
    QValue3DAxis *m_yAxis;
    QValue3DAxis *m_zAxis;

    QPropertyAnimation m_animationCameraX;
    QPropertyAnimation m_animationCameraY;
    QPropertyAnimation m_animationCameraZoom;
    QPropertyAnimation m_animationCameraTarget;

    //Q3DInputHandler *m_inputHandler;

    float m_rangeMinX;
    float m_rangeMinZ;
    float m_stepX;
    float m_stepZ;

    float m_minX;
    float m_minY;
    float m_minZ;

    float m_maxX;
    float m_maxY;
    float m_maxZ;

    float m_defaultAngleX;
    float m_defaultAngleY;
    float m_defaultZoom;
    QVector3D m_defaultTarget;


    void setAxisXRange(float min, float max);
    void setAxisZRange(float min, float max);
    void fillSqrtSinProxy();
    void makeGradients();
};

#endif // SURFACEGRAPH2_H
