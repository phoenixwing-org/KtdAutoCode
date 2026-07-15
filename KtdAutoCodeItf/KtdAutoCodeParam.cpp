/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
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
#include "KtdFileItem.h"

// Kt inside
#include "KtinInclude.h"

//--------------------------------------------------------------------
KtdAutoCodeParam::KtdAutoCodeParam()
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
    , selectedRow(-1) // 13
    , tempItem(nullptr) // 14
    , flagTableChanged(0) // 15
    , ControlOutput(1) // 16
    , OpenedFolder() // 17
    , OpenedFile() // 18
    , RecentFolders() // 100
    , fileList() // 101

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM CONSTRUCTOR

    , KtaCodeParam() {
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
    // selectedRow = -1; // 13
    // tempItem = nullptr; // 14
    // flagTableChanged = 0; // 15
    // ControlOutput = 1; // 16
    // OpenedFolder = ""; // 17
    // OpenedFile = ""; // 18
    // RecentFolders = ""; // 100
    // fileList = ""; // 101

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DESTRUCTOR
}
//--------------------------------------------------------------------
KtdAutoCodeParam::KtdAutoCodeParam(const KtdAutoCodeParam& iOriginal) {
    *this = iOriginal;
}
//--------------------------------------------------------------------
KtdAutoCodeParam& KtdAutoCodeParam::operator=(const KtdAutoCodeParam& iOriginal) {
    KtaCodeParam::operator=(iOriginal);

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
    selectedRow = iOriginal.selectedRow; // 13
    tempItem = iOriginal.tempItem; // 14
    flagTableChanged = iOriginal.flagTableChanged; // 15
    ControlOutput = iOriginal.ControlOutput; // 16
    OpenedFolder = iOriginal.OpenedFolder; // 17
    OpenedFile = iOriginal.OpenedFile; // 18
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
    for (int i = 0; printList && i < spModelMain->rowCount(); i++) {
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
    // 自定义路径
    CurrentFolder = Ktd::getDirRoot() + "data/AutoCode/";
    qDebug() << "CurrentFolder:" << CurrentFolder;
    CurrentFile = CurrentFolder + KT_FILE_KtAutoCode_DATA;
    qDebug() << "CurrentFile:" << CurrentFile;

#if 1
    // 需要时放开
    //  CurrentFile = CurrentFolder + "\\" + "KtdAutoCodeItem.csv";

    // 其他的
    NamePrefix     = "Kt";            // 3
    NameMiddle     = "AutoCode";      // 4
    NameSpace      = "Kt";            // 5
    AppendFunction = "append";        // 6
    SearchStr      = "CurrentFolder"; // 8
    ReplaceStr     = "SourceFolder";  // 9
#endif
}
