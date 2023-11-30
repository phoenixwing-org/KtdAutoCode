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
    : ImgDispStyle(2) // 1
    , ImgColorStyle(4) // 2
    , ImgColorCount(64) // 3
    , isRulerVisible(1) // 4
    , isColorBarVisible(1) // 5
    , isGridVisible(1) // 6
    , isImageVisible(1) // 7
    , isSeriesVisible(1) // 8

// clang-format on
// END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM CONSTRUCTOR
{
}
//--------------------------------------------------------------------
KtdAtcPropertyParam::~KtdAtcPropertyParam() {

    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM DESTRUCTOR

    // clang-format off
    // ImgDispStyle = 2; // 1
    // ImgColorStyle = 4; // 2
    // ImgColorCount = 64; // 3
    // isRulerVisible = 1; // 4
    // isColorBarVisible = 1; // 5
    // isGridVisible = 1; // 6
    // isImageVisible = 1; // 7
    // isSeriesVisible = 1; // 8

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
    ImgDispStyle = iOriginal.ImgDispStyle; // 1
    ImgColorStyle = iOriginal.ImgColorStyle; // 2
    ImgColorCount = iOriginal.ImgColorCount; // 3
    isRulerVisible = iOriginal.isRulerVisible; // 4
    isColorBarVisible = iOriginal.isColorBarVisible; // 5
    isGridVisible = iOriginal.isGridVisible; // 6
    isImageVisible = iOriginal.isImageVisible; // 7
    isSeriesVisible = iOriginal.isSeriesVisible; // 8

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM EQUAL

    return *this;
}
//--------------------------------------------------------------------
int KtdAtcPropertyParam::correctValues() {
    int counter = 0; // count
    if (ImgColorCount < 4) {
        ImgColorCount = 4; // correct
        counter++;
    }
    return counter;
}
//--------------------------------------------------------------------
QString KtdAtcPropertyParam::json() const {
    QString json0 =
        QString("{\"ImgDispStyle\":%1,\"ImgColorStyle\":\"%2\",\"ImgColorCount\":\"%3\"}")
            .arg(ImgDispStyle)
            .arg(ImgColorStyle)
            .arg(ImgColorCount);
    return json0;
}
//--------------------------------------------------------------------
void KtdAtcPropertyParam::registerRead() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCodeItf",
                      QSettings::NativeFormat); // open

    ImgDispStyle  = setting.value("ImgDispStyle").toInt();
    ImgColorStyle = setting.value("ImgColorStyle").toInt();
    ImgColorCount = setting.value("ImgColorCount").toInt();
}
//--------------------------------------------------------------------
void KtdAtcPropertyParam::registerWrite() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCodeItf",
                      QSettings::NativeFormat); // open

    setting.setValue("ImgDispStyle", ImgDispStyle);
    setting.setValue("ImgColorStyle", ImgColorStyle);
    setting.setValue("ImgColorCount", ImgColorCount);
}
