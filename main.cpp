#include "gui/mainwindow.h"
#include "core/database.h"

#include <QApplication>
#include <QThread>

#include <QDateTime>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
     qputenv("QSG_RHI_BACKEND", "opengl");

//    if (!testPlugin())
//        return EXIT_FAILURE;

    if (!createConnection())
        return EXIT_FAILURE;


    QThread::currentThread()->setObjectName("Main Thread");
    qInfo() << "THREAD NAME: " << QThread::currentThread()->objectName();
    a.setOrganizationName("LQT");
    a.setOrganizationDomain("http://www.github.com/wever");
    a.setApplicationName("Ammit");
    a.setApplicationDisplayName("Free-Energy Estimator");
    a.setApplicationVersion("0.1 Beta");

    QDateTime currentTime = QDateTime::currentDateTime();

    QString outTime("2026-02-25");
    QDateTime userTime = QDateTime::fromString(outTime, "yyyy-M-d"); //both must be in same format.

    int expireTime = currentTime.daysTo(userTime);

    if (expireTime < 0) expireTime = 0;

    if (expireTime < 5) {
        QMessageBox msgBox;
        QString url("Warning "
                    +QString(QApplication::applicationName())+".\n" +
                    QString::number(expireTime)+" days to expiration date!!!\n"
            "Download the newest stable version from:\n"
            "https://github.com/wever\n\n");

        msgBox.setTextFormat(Qt::RichText);
        msgBox.warning(nullptr, QObject::tr("Expired Time"), url, QMessageBox::Ok);

    }
    if (expireTime < 1) {
        QMessageBox msgBox;
        QString url("Unable to open "
                    +QString(QApplication::applicationName())+".\n"
            "Download the newest stable version from:\n"
            "https://github.com/wever\n\n");

        msgBox.setTextFormat(Qt::RichText);
        msgBox.critical(nullptr, QObject::tr("Expired Time"), url, QMessageBox::Cancel);
        /*msgBox.critical(nullptr, QObject::tr("Expired Time"),
            QObject::tr("Unable to open "+QString(QApplication::applicationName()).toUtf8()+".\n"
                        "Download the newest stable version from:\n"
                        "https://github.com/wever\n\n"
                        "<a href='http://www.trolltech.com'>Trolltech</a>"
                        "Click Cancel to exit."), QMessageBox::Cancel);*/
        return 0;
    }

    qDebug() << "DATE: " << currentTime << userTime;
    qDebug() << "DAYS TO: " << currentTime.daysTo(userTime);



    MainWindow w;
    w.setWindowState(Qt::WindowMaximized);
    w.show();
    return a.exec();
}
