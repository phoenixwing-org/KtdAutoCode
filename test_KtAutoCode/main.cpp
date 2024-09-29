
// Qt
#include <QApplication>
#include <QDebug>
#include <QTranslator>

// self
#include "test_KtAutoCodeCmd.h"
#include "test_KtAutoCodeDlg.h"
#include <QApplication>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    // step 0 准备：
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication a(argc, argv);

    // 10】变量定义
    test_KtAutoCodeDlg* dialog = nullptr;
    test_KtAutoCodeCmd  command;
    int             execReturn = 0;

    // 20】 构造界面。
    int ec = command.buildDialog();
    qDebug() << "after buildDialog(), ec = " << ec;
    if (0 == ec) {
        dialog = command.giveMyPanel();
        if (nullptr == dialog) ec = 3;
        qDebug() << "after giveMyPanel(), ec = " << ec;
    }

    // 30】show dialog
    if (0 == ec) {
        dialog->show();
        execReturn = a.exec();
    }

    qDebug() << " exit main(), execReturn= " << execReturn;
    return execReturn;
}
