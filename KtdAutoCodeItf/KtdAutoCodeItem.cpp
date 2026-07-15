/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeItem.cpp
 */
// Qt
#include <QDebug>
#include <QSettings>

// std
#include <fstream>
#include <iostream>

// Kt
#include "KtdAutoCodeItem.h"

// Kt inside
#include "KtinInclude.h"

using namespace KevinCAAParamColID; // 枚举的空间
//--------------------------------------------------------------------
KtdAutoCodeItem::KtdAutoCodeItem()
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM CONSTRUCTOR

    // clang-format off
    : NameSuffix() // 1
    , ID(2) // 2
    , Name() // 3
    , ParamString() // 4
    , DataType() // 5
    , TCKind() // 6
    , DefaultValue() // 7
    , CATAttrInOut() // 8
    , IsList(0) // 9
    , IsOnTree(0) // 10
    , Component() // 11
    , ComponentCount(0) // 12
    , IsParamDlg(0) // 13
    , Unit() // 14
    , Author() // 15
    , CreateDate() // 16
    , Notes() // 17

// clang-format on
// END KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM CONSTRUCTOR

{
    // qDebug() << "KtdAutoCodeItem::KtdAutoCodeItem()";
}
//--------------------------------------------------------------------
KtdAutoCodeItem::~KtdAutoCodeItem() {

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM DESTRUCTOR

    // clang-format off
    // NameSuffix = ""; // 1
    // ID = 2; // 2
    // Name = ""; // 3
    // ParamString = ""; // 4
    // DataType = ""; // 5
    // TCKind = ""; // 6
    // DefaultValue = ""; // 7
    // CATAttrInOut = ""; // 8
    // IsList = 0; // 9
    // IsOnTree = 0; // 10
    // Component = ""; // 11
    // ComponentCount = 0; // 12
    // IsParamDlg = 0; // 13
    // Unit = ""; // 14
    // Author = ""; // 15
    // CreateDate = ""; // 16
    // Notes = ""; // 17

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM DESTRUCTOR
}
//--------------------------------------------------------------------
KtdAutoCodeItem::KtdAutoCodeItem(const KtdAutoCodeItem& iOriginal) {
    *this = iOriginal;
}
//--------------------------------------------------------------------
KtdAutoCodeItem& KtdAutoCodeItem::operator=(const KtdAutoCodeItem& iOriginal) {

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM EQUAL

    // clang-format off
    NameSuffix = iOriginal.NameSuffix; // 1
    ID = iOriginal.ID; // 2
    Name = iOriginal.Name; // 3
    ParamString = iOriginal.ParamString; // 4
    DataType = iOriginal.DataType; // 5
    TCKind = iOriginal.TCKind; // 6
    DefaultValue = iOriginal.DefaultValue; // 7
    CATAttrInOut = iOriginal.CATAttrInOut; // 8
    IsList = iOriginal.IsList; // 9
    IsOnTree = iOriginal.IsOnTree; // 10
    Component = iOriginal.Component; // 11
    ComponentCount = iOriginal.ComponentCount; // 12
    IsParamDlg = iOriginal.IsParamDlg; // 13
    Unit = iOriginal.Unit; // 14
    Author = iOriginal.Author; // 15
    CreateDate = iOriginal.CreateDate; // 16
    Notes = iOriginal.Notes; // 17

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM EQUAL

    return *this;
}
//--------------------------------------------------------------------
void KtdAutoCodeItem::dump() {
    qDebug() << "{" << NameSuffix << "," // 1
             << ID << ","                // 2
             << Name << ","              // 3
             << ParamString << ","       // 4
             << DataType << ","          // 5
             << TCKind << ","            // 6
             << DefaultValue << ","      // 7
             << CATAttrInOut << ","      // 8
             << IsList << ","            // 9
             << IsOnTree << ","          // 10
             << Component << ","         // 11
             << ComponentCount << ","    // 12
             << IsParamDlg << ","        // 13
             << Unit << ","              // 14
             << Author << ","            // 15
             << CreateDate << ","        // 16
             << Notes << "}";            // 17
}
//--------------------------------------------------------------------
bool KtdAutoCodeItem::setValue(const QString& iString, int iID) {

    QString str = iString.trimmed();

    // clang-format off
    switch (iID) {
    case ColID::NameSuffix:     NameSuffix     = str;         break; // 1
    case ColID::ID:             ID             = str.toInt(); break; // 2
    case ColID::Name:           Name           = str;         break; // 3
    case ColID::ParamString:    ParamString    = str;         break; // 4
    case ColID::DataType:       DataType       = str;         break; // 5
    case ColID::TCKind:         TCKind         = str;         break; // 6
    case ColID::DefaultValue:   DefaultValue   = str;         break; // 7
    case ColID::CATAttrInOut:   CATAttrInOut   = str;         break; // 8
    case ColID::IsList:         IsList         = str.toInt(); break; // 9
    case ColID::IsOnTree:       IsOnTree       = str.toInt(); break; // 10
    case ColID::Component:      Component      = str;         break; // 11
    case ColID::ComponentCount: ComponentCount = str.toInt(); break; // 12
    case ColID::IsParamDlg:     IsParamDlg     = str.toInt(); break; // 13
    case ColID::Unit:           Unit           = str;         break; // 14
    case ColID::Author:         Author         = str;         break; // 15
    case ColID::CreateDate:     CreateDate     = str;         break; // 16
    case ColID::Notes:          Notes          = str;         break; // 17
    default: return false;
    }

    // clang-format on

    return true;
}
