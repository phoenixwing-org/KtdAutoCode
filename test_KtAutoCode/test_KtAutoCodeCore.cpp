/**
 * @copyright   Kevin
 * @license     MIT
 * @author      Kevin
 * @file        test_KtAutoCodeCore.cpp
 */
// Qt
#include <QDebug>

// kevin
#include "test_KtAutoCodeCore.h"
#include "test_KtAutoCodeDlg.h"
#include "test_KtAutoCodeParam.h"

// cli header
#include "KtAutoCodeItf.h"

//------------------------------------------------
test_KtAutoCodeCore::test_KtAutoCodeCore()
    : parameter(NULL)
    , pretreatState(1) {
    // qDebug() << "test_KtAutoCodeCore::test_KtAutoCodeCore()";
}
//------------------------------------------------
test_KtAutoCodeCore::~test_KtAutoCodeCore() {
    KevinSetNULL(parameter); // outside
}
//------------------------------------------------
int test_KtAutoCodeCore::pretreat() {
    qDebug() << "test_KtAutoCodeCore::pretreat()";
    pretreatState = 1;
    if (NULL == parameter) {
        return pretreatState;
    }

    // your code

    // ok
    pretreatState = 0;
    return pretreatState;
}
//------------------------------------------------
int test_KtAutoCodeCore::calculate() {
    ErrMsg.clear();

    qDebug() << "test_KtAutoCodeCore::calculate()";
    if (pretreatState > 0) {
        ErrMsg = "Error pretreatState > 0";
        return pretreatState;
    }

    int length = 0;

    // fun 1
    int count = kt_auto_code_replace(parameter->KevinString.toLocal8Bit().constData(), "Apple",
                                     parameter->KevinCounter, "E:/workspace/KtAutoCode");
    qDebug() << "cli call: kt_auto_code_replace(...), count=" << count;

    // fun 2
    length = kt_auto_code_append(parameter->KevinString.toLocal8Bit().constData(), "bb");
    qDebug() << "cli call: kt_auto_code_append(...), return length=" << QString::number(length);

    return 0;
}
//------------------------------------------------
int test_KtAutoCodeCore::removeFiles() {
    // fun 2
    int count = kt_auto_code_remove_files("E:/workspace/KtAutoCode", parameter->KevinCounter);
    qDebug() << "cli call: kt_auto_code_remove_files(...), return count=" << QString::number(count);
    return count;
}
