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

#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <Q3DSurface>
#include <QLayout>
#include <vector>
#include <QFrame>
#include <QListWidget>
#include <QGroupBox>
#include <QRadioButton>
#include <QLabel>

#include "surfacegraph2.h"

#include "sidepanel2.h"
#include "colormap.h"


class Widget : public QWidget
{
    Q_OBJECT

    enum colorMapState {
        fontSize = 30,
        nTicks = 6,
        decimalPlaces = 2,
        format = 0
    };

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget();

public slots:


private:
    QVBoxLayout *makePanel(Q3DSurface *graph, QWidget *wid);

    QGroupBox *createProjectionGroup();
    QGroupBox *createSelectionModeGroup();
    QGroupBox *createAxesLabelsGroup();
    QGroupBox *createThemeGroup();

    Q3DSurface *m_graph;

    SidePanel2 *m_sidePanel;

    QVBoxLayout *m_vLayout;

    SurfaceGraph2 *m_modifier;

    QSize m_size;

    ColorMap *m_colorMap;

    QList<QLinearGradient> *m_listGradient;


protected:
    void resizeEvent(QResizeEvent *e) override;
};

#endif // WIDGET_H
