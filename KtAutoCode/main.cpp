/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        main.cpp
 * @brief       main entry of the application
 */

// Qt
#include <QApplication>
#include <QDebug>
#include <QWidget>

// Kt
#include "KtdAutoCodePlugin.h"
#include "KtdAutoCodecmd.h"
#include "KtdBaseView.h"

// std
#include <iostream>

int main(int argc, char* argv[]) {
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling, true);
    QApplication app(argc, argv);

    // register Plugin
    KtdAutoCodePlugin reg;
    reg.registerPlugin(); // register Plugin

    // instantiate command
    KtdAutoCodeCmd cmd;

    int ec = cmd.buildDialog(); // build dialog
    if (ec > 0) {
        qDebug() << "ec = " << ec;
        return ec;
    }

    // windows title
    // default windows title
    cmd.giveMyView()->setWindowTitle(QString::fromUtf8("锟钛 / 自动代码 (Kt Auto Code)"));

    return app.exec();
}
