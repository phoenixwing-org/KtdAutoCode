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
#include "KtdFileItem.h"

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
    , selectedRow(-1) // 13
    , tempItem(nullptr) // 14
    , folderCount(0) // 15
    , fileCount(0) // 16
    , textCount(0) // 17
    , textCounts(0) // 18
    , stringOutput() // 19
    , stringOutputFolder() // 20
    , stringOutputFile() // 21
    , stringOutputText() // 22
    , flagTableChanged(0) // 23
    , ControlOutput(0) // 24
    , outputList() // 25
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
    // selectedRow = -1; // 13
    // tempItem = nullptr; // 14
    // folderCount = 0; // 15
    // fileCount = 0; // 16
    // textCount = 0; // 17
    // textCounts = 0; // 18
    // stringOutput = ""; // 19
    // stringOutputFolder = ""; // 20
    // stringOutputFile = ""; // 21
    // stringOutputText = ""; // 22
    // flagTableChanged = 0; // 23
    // ControlOutput = 0; // 24
    // outputList = ""; // 25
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
    selectedRow = iOriginal.selectedRow; // 13
    tempItem = iOriginal.tempItem; // 14
    folderCount = iOriginal.folderCount; // 15
    fileCount = iOriginal.fileCount; // 16
    textCount = iOriginal.textCount; // 17
    textCounts = iOriginal.textCounts; // 18
    stringOutput = iOriginal.stringOutput; // 19
    stringOutputFolder = iOriginal.stringOutputFolder; // 20
    stringOutputFile = iOriginal.stringOutputFile; // 21
    stringOutputText = iOriginal.stringOutputText; // 22
    flagTableChanged = iOriginal.flagTableChanged; // 23
    ControlOutput = iOriginal.ControlOutput; // 24
    outputList = iOriginal.outputList; // 25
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
