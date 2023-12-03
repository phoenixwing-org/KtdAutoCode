/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAtcPropertyParam.cpp
 */
// Qt
#include <QDebug>
#include <QSettings>

// std
#include <fstream>
#include <iostream>

// Kt
#include "KtdAtcPropertyParam.h"
// inside
#include "../KtdAutoCodeUI/KtinInclude.h"
//--------------------------------------------------------------------
KtdAtcPropertyParam::KtdAtcPropertyParam()
    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM CONSTRUCTOR

    // clang-format off
    : NamePrefix() // 1
    , NameMiddle() // 2
    , ItemSuffix() // 3
    , AppendFunction() // 4
    , SearchStr() // 5
    , ReplaceStr() // 6
    , IsSingleSuffix() // 7

// clang-format on
// END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM CONSTRUCTOR
{
}
//--------------------------------------------------------------------
KtdAtcPropertyParam::~KtdAtcPropertyParam() {

    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM DESTRUCTOR

    // clang-format off
    // NamePrefix = ""; // 1
    // NameMiddle = ""; // 2
    // ItemSuffix = ""; // 3
    // AppendFunction = ""; // 4
    // SearchStr = ""; // 5
    // ReplaceStr = ""; // 6
    // IsSingleSuffix = ; // 7

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM DESTRUCTOR
}
//--------------------------------------------------------------------
KtdAtcPropertyParam::KtdAtcPropertyParam(const KtdAtcPropertyParam& iOriginal) {
    *this = iOriginal;
}
//--------------------------------------------------------------------
KtdAtcPropertyParam& KtdAtcPropertyParam::operator=(const KtdAtcPropertyParam& iOriginal) {

    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM EQUAL

    // clang-format off
    NamePrefix = iOriginal.NamePrefix; // 1
    NameMiddle = iOriginal.NameMiddle; // 2
    ItemSuffix = iOriginal.ItemSuffix; // 3
    AppendFunction = iOriginal.AppendFunction; // 4
    SearchStr = iOriginal.SearchStr; // 5
    ReplaceStr = iOriginal.ReplaceStr; // 6
    IsSingleSuffix = iOriginal.IsSingleSuffix; // 7

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM EQUAL

    return *this;
}
//--------------------------------------------------------------------
int KtdAtcPropertyParam::correctValues() {
    int counter = 0; // count
                     // TODO
    return counter;
}
//--------------------------------------------------------------------
QString KtdAtcPropertyParam::json() const {
    QString json0;
    //  TODO =
    //    QString("{\"ImgDispStyle\":%1,\"ImgColorStyle\":\"%2\",\"ImgColorCount\":\"%3\"}")
    //        .arg(ImgDispStyle)
    //        .arg(ImgColorStyle)
    //        .arg(ImgColorCount);
    return json0;
}
//--------------------------------------------------------------------
void KtdAtcPropertyParam::registerRead() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCode",
                      QSettings::NativeFormat); // open

    // ImgDispStyle  = setting.value("ImgDispStyle").toInt();
    // ImgColorStyle = setting.value("ImgColorStyle").toInt();
    // ImgColorCount = setting.value("ImgColorCount").toInt();
}
//--------------------------------------------------------------------
void KtdAtcPropertyParam::registerWrite() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCode",
                      QSettings::NativeFormat); // open

    //   setting.setValue("ImgDispStyle", ImgDispStyle);
    //   setting.setValue("ImgColorStyle", ImgColorStyle);
    //   setting.setValue("ImgColorCount", ImgColorCount);
}
