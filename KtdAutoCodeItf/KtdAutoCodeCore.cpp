/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCore.cpp
 */
// Qt
#include <QByteArray>
#include <QDataStream>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QString>

// Kt
#include "public/KtdAutoCodeCore.h"
#include "public/KtdAutoCodeParam.h"

//------------------------------------------------
KtdAutoCodeCore::KtdAutoCodeCore()
    : parameter(NULL)
    , _pretreat(1000) {
    // KT_DEBUG_FUNCTION_NAME_QT();
}
//------------------------------------------------
KtdAutoCodeCore::~KtdAutoCodeCore() {
    // KTSetNULL(parameter); // outside
}
//------------------------------------------------
KtCode KtdAutoCodeCore::calculate() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (_pretreat > 0) {
        return _pretreat;
    }
    return 1003; // unfinished
}
//-------------------------------------------------
KtCode KtdAutoCodeCore::calculateColorTable() {
    if (!parameter) return KT_E_POINTER;

    return 0;
}
//-------------------------------------------------
KtCode KtdAutoCodeCore::parseFileToData() {
    if (!parameter) return KT_E_POINTER;

    KT_DEBUG_FUNCTION_NAME_QT();
    QString   filePath = parameter->CurrentFolder + "/" + parameter->CurrentFile;
    QFileInfo fi(filePath);
    if (!fi.exists()) {
        qDebug() << "file is not exist:" << filePath;
        return KT_E_FILE_EXISTS;
    }

    QString suffix = fi.suffix().toLower(); // suffix
    qDebug() << "suffix :" << suffix;
    if (suffix != "json") {
        qDebug() << "suffix  is not json";
        return KT_E_FILE_PARSE;
    }

    // read json
    KtCode code = 0; // update property
    qDebug() << __FUNCTION__ << "TODO Read json";

    return code;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::pretreat() {
    KT_DEBUG_FUNCTION_NAME_QT();
    _pretreat = 1001;
    if (NULL == parameter) {
        return _pretreat;
    }
    _pretreat = 1002; // unfinished
    return _pretreat;
}
//------------------------------------------------
void KtdAutoCodeCore::start(const std::unique_ptr<KtdAutoCodeItem>& lch, KtinError* err) {
}
