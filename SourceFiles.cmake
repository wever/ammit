
set(TS_FILES ammit_en_US.ts)


if(WIN32)
    set(sysinfo_SOURCES
        core/sysinfo/sysinfo.cpp
        core/sysinfo/sysinfo_windows.cpp
        )
    set(sysinfo_HEADERS
        core/sysinfo/sysinfo.h
        core/sysinfo/sysinfo_windows.h
        )
elseif(UNIX)
    set(sysinfo_SOURCES
        core/sysinfo/sysinfo.cpp
        core/sysinfo/sysinfo_linux.cpp
        )
    set(sysinfo_HEADERS
        core/sysinfo/sysinfo.h
        core/sysinfo/sysinfo_linux.h
        )
elseif(APPLE)
    set(sysinfo_SOURCES
        core/sysinfo/sysinfo.cpp
        core/sysinfo/sysinfo_mac.cpp
        )
    set(sysinfo_HEADERS
        core/sysinfo/sysinfo.h
        core/sysinfo/sysinfo_mac.h
        )
endif()

set(ammit_HEADERS
    core/database.h
    gui/mainwindow.h
    gui/adddialog.h
    gui/whamform.h
    gui/mbarform.h
    gui/findfiledialog.h
    gui/widgetcharts.h
    gui/plotwidgetframe.h
    gui/contentcharts.h

    #[[
    core/readfiles.h
    core/matrix2d.h
    core/histogram.h
    core/histogram2d.h
    core/scf.h
    core/mbar.h
    core/wham.h
    core/core.h
    core/constants.h
    core/util.h
    ]]#

    charts/chart.h
    charts/chartview.h
    charts/surfacegraph.h
    charts/surfacewidget.h
    charts/sidepanel.h

    3d_surface/widget.h
    3d_surface/colormap.h
    3d_surface/renderarea.h
    3d_surface/surfacegraph2.h
    3d_surface/colormaprenderarea.h
    3d_surface/gradient.h
    3d_surface/custominputhandler.h
    3d_surface/sidepanel2.h

    ${sysinfo_HEADERS}
    )

set(ammit_SOURCES
    main.cpp
    gui/mainwindow.cpp
    gui/adddialog.cpp
    gui/whamform.cpp
    gui/mbarform.cpp
    gui/findfiledialog.cpp
    gui/widgetcharts.cpp
    gui/plotwidgetframe.cpp
    gui/contentcharts.cpp

    #[[
    core/readfiles.cpp
    core/histogram.cpp
    core/histogram2d.cpp
    core/scf.cpp
    core/mbar.cpp
    core/wham.cpp
    core/core.cpp
    ]]#

    charts/chart.cpp
    charts/chartview.cpp
    charts/surfacewidget.cpp
    charts/surfacegraph.cpp
    charts/sidepanel.cpp

    3d_surface/widget.cpp
    3d_surface/colormap.cpp
    3d_surface/renderarea.cpp
    3d_surface/surfacegraph2.cpp
    3d_surface/colormaprenderarea.cpp
    3d_surface/gradient.cpp
    3d_surface/custominputhandler.cpp
    3d_surface/sidepanel2.cpp

    ${sysinfo_SOURCES}
    ${TS_FILES}
  )

set(ammit_RESOURCES
    gui/whamform.ui
    gui/pmfdialog.ui
  )

#qt5_wrap_ui(ammit_SOURCES SOURCES gui/whamform.ui gui/pmfdialog.ui)
