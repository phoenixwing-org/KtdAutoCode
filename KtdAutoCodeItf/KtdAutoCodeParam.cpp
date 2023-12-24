/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeParam.cpp
 */

// std
#include <fstream>
#include <iostream>

// Qt
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QProcessEnvironment>
#include <QSettings>
#include <QStandardPaths>

// Kt
#include "KtdAutoCodeParam.h"
#include "KtdAutoCodeTableModel.h"

// Kt inside
#include "KtinInclude.h"

//--------------------------------------------------------------------
KtdAutoCodeParam::KtdAutoCodeParam(QObject* parent)
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM CONSTRUCTOR

    // clang-format off
    : CurrentFolder() // 1
    , CurrentFile() // 2
    , NamePrefix("Kt") // 3
    , NameMiddle() // 4
    , NameSpace("Kt") // 5
    , AppendFunction("append") // 6
    , suffixList() // 7
    , SearchStr("AutoCode") // 8
    , ReplaceStr() // 9
    , IsSingleSuffix(1) // 10
    , ControlReplace(1<<2) // 11
    , spModelMain(nullptr) // 12
    , RecentFolders() // 100
    , fileList() // 101

// clang-format on
// END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM CONSTRUCTOR
    , QObject(parent) {
    // url for debug
    spModelMain = std::make_shared<KtdAutoCodeTableModel>();
}
//--------------------------------------------------------------------
KtdAutoCodeParam::~KtdAutoCodeParam() {
    spModelMain = nullptr; // 12

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DESTRUCTOR

    // clang-format off
    // CurrentFolder = ""; // 1
    // CurrentFile = ""; // 2
    // NamePrefix = "Kt"; // 3
    // NameMiddle = ""; // 4
    // NameSpace = "Kt"; // 5
    // AppendFunction = "append"; // 6
    // suffixList = ""; // 7
    // SearchStr = "AutoCode"; // 8
    // ReplaceStr = ""; // 9
    // IsSingleSuffix = 1; // 10
    // ControlReplace = 1<<2; // 11
    // spModelMain = nullptr; // 12
    // RecentFolders = ""; // 100
    // fileList = ""; // 101

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DESTRUCTOR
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
    CurrentFolder = iOriginal.CurrentFolder; // 1
    CurrentFile = iOriginal.CurrentFile; // 2
    NamePrefix = iOriginal.NamePrefix; // 3
    NameMiddle = iOriginal.NameMiddle; // 4
    NameSpace = iOriginal.NameSpace; // 5
    AppendFunction = iOriginal.AppendFunction; // 6
    suffixList = iOriginal.suffixList; // 7
    SearchStr = iOriginal.SearchStr; // 8
    ReplaceStr = iOriginal.ReplaceStr; // 9
    IsSingleSuffix = iOriginal.IsSingleSuffix; // 10
    ControlReplace = iOriginal.ControlReplace; // 11
    spModelMain = iOriginal.spModelMain; // 12
    RecentFolders = iOriginal.RecentFolders; // 100
    fileList = iOriginal.fileList; // 101

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM EQUAL

    return *this;
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::dump(bool printList) {
    qDebug() << "{" << NamePrefix << "," << NameMiddle << "," << NameSpace << "," << AppendFunction
             << "," << SearchStr << "," << ReplaceStr << "," << CurrentFolder << "," << CurrentFile
             << "}";

    // print list
    for (int i = 0; i < printList && spModelMain->rowCount(); i++) {
        std::unique_ptr<KtdAutoCodeItem>& item = spModelMain->getItemByRow(i);
        if (item) item->dump();
    }
}
//--------------------------------------------------------------------
QString KtdAutoCodeParam::json() const {
    QString json0 =
        QString("{\"NamePrefix\":\"%2\",\"NameMiddle\":\"%3\"}").arg(NamePrefix).arg(NameMiddle);
    return json0;
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::setDebugData() {
    // TODO 自定义路径
    CurrentFolder = QProcessEnvironment::systemEnvironment().value("KT_ROOT");
    if (CurrentFolder.length() == 0) {
        CurrentFolder = "E:\\KtRoot\\data\\AutoCode";
    }
    else {
        CurrentFolder.append("\\data\\AutoCode");
    }

    // 设置路径
    CurrentFile = CurrentFolder + "\\" + KT_FILE_KtAutoCode_DATA;

#if 0
    // 需要时放开
    //  CurrentFile = CurrentFolder + "\\" + "KtdAutoCodeItem.csv";

    // 其他的
    NamePrefix     = "Kt";        // 3
    NameMiddle     = "AutoCode";  // 4
    NameSpace      = "Kt";        // 5
    AppendFunction = "append";    // 6
    SearchStr      = "AutoCode";  // 8
    ReplaceStr     = "SmartCode"; // 9
#endif
}
