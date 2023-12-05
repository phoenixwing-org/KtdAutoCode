/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCore.cpp
 */
// Qt
#include <QDataStream>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QString>

// QJson
#include <QByteArray>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

// Kt
#include "public/KtdAutoCodeCore.h"
#include "public/KtdAutoCodeItem.h"
#include "public/KtdAutoCodeParam.h"
#include "public/KtdAutoCodeTableModel.h"
#include "public/KtinError.h"

// Kt inside
#include "KtdAutoCodeCore.h"
#include "KtinInclude.h"

//------------------------------------------------
KtdAutoCodeCore::KtdAutoCodeCore()
    : parameter(NULL)
    , _pretreat(1000) {
    // KT_DEBUG_FUNCTION_NAME_QT();
}
//------------------------------------------------
KtdAutoCodeCore::~KtdAutoCodeCore() {
    // KTSetNULL(parameter); // outside
}
//------------------------------------------------
KtCode KtdAutoCodeCore::calculate() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (_pretreat > 0) {
        return _pretreat;
    }
    return 1003; // unfinished
}
//-------------------------------------------------
KtCode KtdAutoCodeCore::calculateColorTable() {
    if (!parameter) return KT_E_POINTER;

    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAutoCodeCore::configOfAppRead() {
    if (!parameter) return KT_E_INVALIDARG;
    KT_DEBUG_FUNCTION_NAME_QT();
    // TODO use file loader
    // TODO read from
    // C:\Users\xxx\AppData\Roaming\Kuntai\KtAutoCode\KtAutoCodeUserData.json

    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir    dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/Kuntai/" + KT_APPNAME_KtAutoCode);
    QString fileName = dir.path() + "/" + KT_FILE_KtAutoCode_CONFIG;
    QFile   file(fileName);

    qDebug() << __FUNCTION__ << "To load config from file " << fileName;

    if (!file.exists()) {
        qDebug() << __FUNCTION__ << fileName << " does not exist";
        // KT_ERROR(err, KtinError::FileNotExists, fileName + " does not exist")
        return KT_E_FILE_EXISTS;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << __FUNCTION__ << "Error when opening " << fileName;
        // TODO  KT_ERROR(err, KtinError::IOError, "Error when opening " + fileName)
        return KT_E_FILE_OPEN;
    }

    QByteArray data = file.readAll();
    if (file.isOpen()) file.close();

    if (data.isNull() || data.isEmpty()) {
        qDebug() << __FUNCTION__ << "IO error or empty file " << fileName;
        // TODO KT_ERROR(err, KtinError::IOError, "IO error or empty file " + fileName)
        return KT_E_FILE_PARSE;
    }

    QJsonParseError jsonErr;
    QJsonDocument   doc = QJsonDocument::fromJson(data, &jsonErr);

    if (doc.isNull()) {
        qDebug() << __FUNCTION__ << " Error while loading json document: " << jsonErr.errorString();
        // TODO   KT_ERROR(err, KtinError::JsonParseError, "Parsing JSON error: " +
        // jsonErr.errorString())
        return KT_E_FILE_PARSE;
    }

    if (!doc.isObject()) {
        qDebug() << __FUNCTION__ << " Loaded json document is not object";
        // TODO KT_ERROR(err, KtinError::InvalidFileFormat, "Invalid JSON data")
        return KT_E_FILE_PARSE;
    }

    // load data into member variables
    parameter->CurrentFolder = doc.object()[ "operateDirectory" ].toString();
    parameter->SearchStr     = doc.object()[ "stringSearch" ].toString();
    parameter->ReplaceStr    = doc.object()[ "stringReplace" ].toString();

    // TODO: directories

    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAutoCodeCore::configOfAppSave(KtinError* err) {
    if (!parameter) return KT_E_INVALIDARG;
    // 获取配置文件路径
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    // 创建文件夹
    QDir dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/Kuntai/" + KT_APPNAME_KtAutoCode);
    qDebug() << __FUNCTION__ << "Directory to write Item configuration: " << dir.path();

    //  如果目录不存在，则创建它
    if (!dir.exists()) {
        qDebug() << __FUNCTION__ << dir.path() << " does not exist.";
        // 创建目录
        if (!dir.mkpath(dir.path())) {
            qDebug() << __FUNCTION__ << dir.path() << " cannot be created.";
            return KT_E_FAIL;
        }
        else {
            qDebug() << __FUNCTION__ << dir.path() << " created.";
        }
    }

    // 打开文件
    QString filePath = dir.absolutePath() + "/" + KT_FILE_KtAutoCode_CONFIG;
    QFile   fileToWrite(filePath);

    // 如果无法打开文件，则抛出异常
    if (!fileToWrite.open(QIODevice::WriteOnly | QIODevice::Text)) {
        KT_ERROR(err, KtinError::IOError, "Cannot open file " + filePath);
        return KT_E_FILE_OPEN;
    }
    // serialize the data into json
    QJsonObject jsRoot{{"defaultEncoding", "utf8"},
                       {"version", "4.0"},
                       {"operateDirectory", parameter->CurrentFolder},
                       {"stringSearch", parameter->SearchStr},
                       {"stringReplace", parameter->ReplaceStr}};

    // QJsonObject jsObj;
    // jsObj.insert("directories", parameter->RecentFolders); // 1

    QJsonDocument doc(jsRoot); // doc
    QByteArray    data = doc.toJson(QJsonDocument::Indented);
    if (0 > fileToWrite.write(data)) {
        KT_ERROR(err, KtinError::IOError, "Error writing to file " + filePath);
        if (fileToWrite.isOpen()) fileToWrite.close();
        return KT_E_FAIL;
    }

    fileToWrite.flush();
    fileToWrite.close();
    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAutoCodeCore::configOfClassSave(const QString& filePath, KtinError* err) {
    if (!parameter) return KT_E_INVALIDARG;
    qDebug() << __FUNCTION__ << " write to " << filePath;

    // 获取配置文件路径
    QFileInfo fileInfo(filePath);
    if (fileInfo.suffix().toLower() != "json") {
        qDebug() << __FUNCTION__ << filePath << " suffix is not json.";
        return KT_E_INVALIDARG;
    }

    // 打开文件
    QFile fileToWrite(filePath);

    // 如果无法打开文件，则抛出异常
    if (!fileToWrite.open(QIODevice::WriteOnly | QIODevice::Text)) {
        KT_ERROR(err, KtinError::IOError, "Cannot open file " + filePath);
        return KT_E_FILE_OPEN;
    }
    // serialize the data into json
    QJsonObject jsRoot{{"type", "100106"},
                       {"version", "4.0"},
                       {"NamePrefix", parameter->NamePrefix},
                       {"NameMiddle", parameter->NameMiddle},
                       {"NameSpace", parameter->NameSpace},
                       {"AppendFunction", parameter->AppendFunction}};

    // 获得数组
    KtdAutoCodeModelBackend& backend = parameter->spModelMain->getModelBackend();

    QJsonArray jsArr;
    for (size_t i = 0; i < backend.size(); i++) {
        std::unique_ptr<KtdAutoCodeItem>& item = backend[ i ];
        if (!item) continue;
        // Json 数组
        QJsonObject jsObj;

        // clang-format off

        jsObj.insert("NameSuffix", item->NameSuffix);         // 1
        jsObj.insert("ID", item->ID);                         // 2
        jsObj.insert("Name", item->Name);                     // 3
        jsObj.insert("ParamString", item->ParamString);       // 4
        jsObj.insert("DataType", item->DataType);             // 5
        jsObj.insert("TCKind", item->TCKind);                 // 6
        jsObj.insert("DefaultValue", item->DefaultValue);     // 7
        jsObj.insert("CATAttrInOut", item->CATAttrInOut);     // 8
        jsObj.insert("IsList", item->IsList);                 // 9
        jsObj.insert("IsOnTree", item->IsOnTree);             // 10
        jsObj.insert("Component", item->Component);           // 11
        jsObj.insert("ComponentCount", item->ComponentCount); // 12
        jsObj.insert("IsParamDlg", item->IsParamDlg);         // 13
        jsObj.insert("Unit", item->Unit);                     // 14
        jsObj.insert("Author", item->Author);                 // 15
        jsObj.insert("CreateDate", item->CreateDate);         // 16
        jsObj.insert("Notes", item->Notes);                   // 17

        // clang-format on

        jsArr.append(jsObj);
    }

    // configurations
    jsRoot.insert("configurations", jsArr);

    QJsonDocument doc(jsRoot); // doc
    QByteArray    data = doc.toJson(QJsonDocument::Indented);
    if (0 > fileToWrite.write(data)) {
        KT_ERROR(err, KtinError::IOError, "Error writing to file " + filePath);
        if (fileToWrite.isOpen()) fileToWrite.close();
        return KT_E_FAIL;
    }

    fileToWrite.flush();
    fileToWrite.close();
    return 0;
}
//-------------------------------------------------
KtCode KtdAutoCodeCore::parseFileToData() {
    if (!parameter) return KT_E_POINTER;

    KT_DEBUG_FUNCTION_NAME_QT();
    QFileInfo file(parameter->CurrentFile);
    if (!file.exists()) {
        qDebug() << "file is not exist:" << parameter->CurrentFile;
        return KT_E_FILE_EXISTS;
    }

    QString suffix = file.suffix().toLower(); // suffix
    qDebug() << "suffix :" << suffix;
    if (suffix != "json") {
        qDebug() << "suffix  is not json";
        return KT_E_FILE_PARSE;
    }

    // read json
    KtCode code = 0; // update property
    qDebug() << __FUNCTION__ << "TODO Read json";

    return code;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::pretreat() {
    KT_DEBUG_FUNCTION_NAME_QT();
    _pretreat = 1001;
    if (NULL == parameter) {
        return _pretreat;
    }
    _pretreat = 1002; // unfinished
    return _pretreat;
}
//------------------------------------------------
void KtdAutoCodeCore::start(const std::unique_ptr<KtdAutoCodeItem>& lch, KtinError* err) {
    // KT_DEBUG_FUNCTION_NAME_QT();
    // TODO start
}