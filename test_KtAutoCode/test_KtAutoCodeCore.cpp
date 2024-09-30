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

    int code = 0;
    KtAc::setCurrentFolder("E:/Temp/Search"); // set folder

    bool isFileRename   = false;
    bool isTextReplace  = true;
    bool isFolderRename = false;
    bool isReplace      = true;

    KtAc::setTextControl(isFileRename, isTextReplace,
                         isFolderRename); // set text control

    // fun replace file
    code = KtAc::folderFileTextReplace(parameter->KevinString.toLocal8Bit().constData(), "Apple",
                                       isReplace);
    qDebug() << "cli call: KtAc::folderFileTextReplace(...), code=" << code;

    return code;
}
//------------------------------------------------
int test_KtAutoCodeCore::removeFiles() {
    // fun 2
    return 1;
}
