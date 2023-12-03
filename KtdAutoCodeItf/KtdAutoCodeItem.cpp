/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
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

//--------------------------------------------------------------------
KtdAutoCodeItem::KtdAutoCodeItem()
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM CONSTRUCTOR

    // clang-format off
    : NameSuffix() // 1
    , ID("2") // 2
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
    // ID = "2"; // 2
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
    // std::cout << "{\"FontSize\":" << FontSize << " }" << std::endl;
}
//--------------------------------------------------------------------
bool KtdAutoCodeItem::setValue(const QString& iString, int iID) {

    QString str = iString.trimmed();

    switch (iID) {
    case KevinCAAParamColID::NameSuffix:
        NameSuffix = str;
        break;
    case KevinCAAParamColID::ID:
        // TODO  ID = static_cast<int>(str);
        break;
    case KevinCAAParamColID::Name:
        Name = str;
        break;
    case KevinCAAParamColID::ParamString:
        ParamString = str;
        break;
    case KevinCAAParamColID::DataType:
        DataType = str;
        break;
    case KevinCAAParamColID::TCKind:
        TCKind = str;
        break;
    case KevinCAAParamColID::DefaultValue:
        DefaultValue = str;
        break;
    case KevinCAAParamColID::CATAttrInOut:
        CATAttrInOut = str;
        break;
    case KevinCAAParamColID::IsList:
        // TODO  IsList = GetBooleanStringValue(str);
        break;
    case KevinCAAParamColID::IsOnTree:
        // TODO IsOnTree = GetBooleanStringValue(str);
        break;
    case KevinCAAParamColID::Component:
        Component = str;
        break;
    case KevinCAAParamColID::ComponentCount:
        // TODO  ComponentCount = static_cast<int>(str);
        break;
    case KevinCAAParamColID::IsParamDlg:
        // TODO  IsParamDlg = static_cast<int>(str); // GetBooleanStringValue(str);
        break;
    case KevinCAAParamColID::Unit:
        Unit = str;
        break;
    case KevinCAAParamColID::Author:
        Author = str;
        break;
    case KevinCAAParamColID::CreateDate:
        CreateDate = str;
        break;
    case KevinCAAParamColID::Notes:
        Notes = str;
        break;
    default:
        return false;
    }

    return true;
}