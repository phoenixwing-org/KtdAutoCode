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
    , NameMiddle("AutoCode") // 4
    , NameSpace("Kt") // 5
    , AppendFunction("append") // 6
    , suffixList() // 7
    , SearchStr("AutoCode") // 8
    , ReplaceStr("SmartCode") // 9
    , IsSingleSuffix(1) // 10
    , spModelMain(nullptr) // 11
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
    // NameMiddle = "AutoCode"; // 4
    // NameSpace = "Kt"; // 5
    // AppendFunction = "append"; // 6
    // suffixList = ""; // 7
    // SearchStr = "AutoCode"; // 8
    // ReplaceStr = "SmartCode"; // 9
    // IsSingleSuffix = 1; // 10
    // spModelMain = nullptr; // 11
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
    spModelMain = iOriginal.spModelMain; // 11
    RecentFolders = iOriginal.RecentFolders; // 100
    fileList = iOriginal.fileList; // 101

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM EQUAL

    return *this;
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::dump() {
    std::cout << "NameMiddle:" << NameMiddle.toLocal8Bit().constData() // br
              << "NamePrefix:" << NamePrefix.toLocal8Bit().constData() // br
              << std::endl;
}
//--------------------------------------------------------------------
QString KtdAutoCodeParam::json() const {
    QString json0 =
        QString("{\"NamePrefix\":\"%2\",\"NameMiddle\":\"%3\"}").arg(NamePrefix).arg(NameMiddle);
    return json0;
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::registerRead() {
    KT_DEBUG_FUNCTION_NAME_QT();
    // TODO use file loader
    // TODO read from
    // C:\Users\xxx\AppData\Roaming\Kuntai\KtAutoCode\KtAutoCodeUserData.json

    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir    dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/" + KT_APPNAME_KtAutoCode);
    QString fileName = dir.path() + "/" + KT_FILE_KtAutoCode_CONFIG;
    QFile   file(fileName);

    qDebug() << __FUNCTION__ << "To load config from file " << fileName;

    if (!file.exists()) {
        qDebug() << __FUNCTION__ << fileName << " does not exist";
        // KT_ERROR(err, KtinError::FileNotExists, fileName + " does not exist")
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << __FUNCTION__ << "Error when opening " << fileName;
        // TODO  KT_ERROR(err, KtinError::IOError, "Error when opening " + fileName)
        return;
    }

    QByteArray data = file.readAll();
    if (file.isOpen()) file.close();

    if (data.isNull() || data.isEmpty()) {
        qDebug() << __FUNCTION__ << "IO error or empty file " << fileName;
        // TODO KT_ERROR(err, KtinError::IOError, "IO error or empty file " + fileName)
        return;
    }

    QJsonParseError jsonErr;
    QJsonDocument   doc = QJsonDocument::fromJson(data, &jsonErr);

    if (doc.isNull()) {
        qDebug() << __FUNCTION__ << " Error while loading json document: " << jsonErr.errorString();
        // TODO   KT_ERROR(err, KtinError::JsonParseError, "Parsing JSON error: " +
        // jsonErr.errorString())
        return;
    }

    if (!doc.isObject()) {
        qDebug() << __FUNCTION__ << " Loaded json document is not object";
        // TODO KT_ERROR(err, KtinError::InvalidFileFormat, "Invalid JSON data")
        return;
    }

    // load data into member variables
    CurrentFolder = doc.object()[ "operateDirectory" ].toString();
    SearchStr     = doc.object()[ "stringSearch" ].toString();
    ReplaceStr    = doc.object()[ "stringReplace" ].toString();

    // TODO: directories
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::registerWrite() {
    KT_DEBUG_FUNCTION_NAME_QT();
    // TODO use file loader
    // TODO write json to
    // C:\Users\Administrator\AppData\Roaming\Kuntai\KtAutoCode\KtAutoCodeUserData.json
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::saveToFile(KtinError* err) {
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation);
    QDir    dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/" + KT_APPNAME_KtAutoCode);
    qDebug() << __FUNCTION__ << "Directory to write Item configuration: " << dir.path();
    if (!dir.exists()) {
        qDebug() << __FUNCTION__ << dir.path() << " does not exist.";
        if (!dir.mkpath(dir.path())) {
            qDebug() << __FUNCTION__ << dir.path() << " cannot be created.";
        }
        else {
            qDebug() << __FUNCTION__ << dir.path() << " created.";
        }
    }

    QFile fileToWrite(dir.absolutePath() + "/" + KT_FILE_KtAutoCode_CONFIG);

    if (!fileToWrite.open(QIODevice::WriteOnly | QIODevice::Text)) {
        KT_ERROR(err, KtinError::IOError,
                 "Cannot open file " + dir.path() + "/" + KT_FILE_KtAutoCode_CONFIG);
        return;
    }

    // serialize the data into json
    QJsonObject   jsObj{{"NamePrefix", NamePrefix}, {"NameMiddle", NameMiddle}};
    QJsonDocument doc(jsObj);
    QByteArray    data = doc.toJson(QJsonDocument::Indented);

    if (0 > fileToWrite.write(data)) {
        KT_ERROR(err, KtinError::IOError,
                 "Error writing to file " + dir.path() + "/" + KT_FILE_KtAutoCode_CONFIG);
        if (fileToWrite.isOpen()) fileToWrite.close();
        return;
    }

    fileToWrite.flush();
    fileToWrite.close();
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
    CurrentFile = CurrentFolder + "\\" + "KtdAutoCodeItem.csv";

    // 其他的
    NamePrefix     = "Kt";        // 3
    NameMiddle     = "AutoCode";  // 4
    NameSpace      = "Kt";        // 5
    AppendFunction = "append";    // 6
    SearchStr      = "AutoCode";  // 8
    ReplaceStr     = "SmartCode"; // 9
}