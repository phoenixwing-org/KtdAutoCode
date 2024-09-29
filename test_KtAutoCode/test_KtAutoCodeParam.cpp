/**
 * @copyright   Kevin
 * @license     MIT
 * @author      Kevin
 * @file        test_KtAutoCodeParam.cpp
 */
// Qt
#include <QDebug>
#include <QSettings>

// std
#include <fstream>
#include <iostream>

// kevin
#include "test_KtAutoCodeParam.h"

//--------------------------------------------------------------------
test_KtAutoCodeParam::test_KtAutoCodeParam(QObject* parent)

    // START KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM CONSTRUCTOR

    // clang-format off
    : KevinString("Auto Code Test") // 1
    , KevinCounter(5) // 2
    , KevinLength(180) // 3
    , ErrorCode(0) // 100

// clang-format on
// END KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM CONSTRUCTOR

{
    // qDebug() << "test_KtAutoCodeParam::test_KtAutoCodeParam()";
}
//--------------------------------------------------------------------
test_KtAutoCodeParam::~test_KtAutoCodeParam() {

    // START KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM DESTRUCTOR

    // clang-format off
    // KevinString = "Auto Code Test"; // 1
    // KevinCounter = 5; // 2
    // KevinLength = 180; // 3
    // ErrorCode = 0; // 100

    // clang-format on
    // END KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM DESTRUCTOR
}
//--------------------------------------------------------------------
test_KtAutoCodeParam::test_KtAutoCodeParam(const test_KtAutoCodeParam& iOriginal) {
    *this = iOriginal;
}
//--------------------------------------------------------------------
test_KtAutoCodeParam& test_KtAutoCodeParam::operator=(const test_KtAutoCodeParam& iOriginal) {

    // START KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM EQUAL

    // clang-format off
    KevinString = iOriginal.KevinString; // 1
    KevinCounter = iOriginal.KevinCounter; // 2
    KevinLength = iOriginal.KevinLength; // 3
    ErrorCode = iOriginal.ErrorCode; // 100

    // clang-format on
    // END KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM EQUAL

    return *this;
}
