/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeParam.cpp
 */
// Qt
#include <QDebug>
#include <QSettings>

// std
#include <iostream>

// Kt
#include "public/KtdAtcPropertyParam.h"
#include "public/KtdAutoCodeParam.h"

//--------------------------------------------------------------------
KtdAutoCodeParam::KtdAutoCodeParam(QObject* parent)
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM CONSTRUCTOR

    // clang-format off
    : receiverTable() // 1
    , propParam(nullptr) // 2
    , FileName() // 3
    , FilePath() // 4
    , isModified(0) // 100

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM CONSTRUCTOR
    , QObject(parent) {
    // KT_DEBUG_FUNCTION_NAME_QT();

    propParam = std::make_shared<KtdAtcPropertyParam>(); // initial smart
}
//--------------------------------------------------------------------
KtdAutoCodeParam::~KtdAutoCodeParam() {

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DESTRUCTOR

    // clang-format off
    // receiverTable = ; // 1
    // propParam = nullptr; // 2
    // FileName = ""; // 3
    // FilePath = ""; // 4
    // isModified = 0; // 100

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DESTRUCTOR

    propParam = nullptr; // release
}
//--------------------------------------------------------------------
KtdAutoCodeParam::KtdAutoCodeParam(const KtdAutoCodeParam& iOriginal)
    : QObject(iOriginal.parent()) {
    *this = iOriginal;
}
//--------------------------------------------------------------------
KtdAutoCodeParam& KtdAutoCodeParam::operator=(const KtdAutoCodeParam& iOriginal) {

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM EQUAL

    // clang-format off
    receiverTable = iOriginal.receiverTable; // 1
    propParam = iOriginal.propParam; // 2
    FileName = iOriginal.FileName; // 3
    FilePath = iOriginal.FilePath; // 4
    isModified = iOriginal.isModified; // 100

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM EQUAL

    return *this;
}
//--------------------------------------------------------------------
QString KtdAutoCodeParam::json() const {
    QString json0 =
        QString("{\"FileName\":\"%2\",\"FilePath\":\"%3\"}").arg(FileName).arg(FilePath);
    return json0;
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::registerRead() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCodeItf",
                      QSettings::NativeFormat); // open

    FileName = setting.value("FileName").toString();
    FilePath = setting.value("FilePath").toString();
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::registerWrite() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCodeItf",
                      QSettings::NativeFormat); // open

    setting.setValue("FileName", FileName);
    setting.setValue("FilePath", FilePath);
}
