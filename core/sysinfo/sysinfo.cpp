#include "sysinfo.h"

#include <QtGlobal>
#ifdef Q_OS_WIN
    #include "sysinfo_windows.h"
#elif defined(Q_OS_MAC)
    #include "sysinfo_mac.h"
#elif defined(Q_OS_LINUX)
    #include "sysinfo_linux.h"
#endif

SysInfo& SysInfo::instance()
{
    #ifdef Q_OS_WIN
        static SysInfoWindowsImpl singleton;
    #elif defined(Q_OS_MAC)
        static SysInfoMacImpl singleton;
    #elif defined(Q_OS_LINUX)
        static SysInfoLinuxImpl singleton;
    #endif

    return singleton;
}

SysInfo::SysInfo()
{
}

SysInfo::~SysInfo()
{
}
