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
    : NameMiddle() // 1
    , NamePrefix() // 2
    , BaseDir() // 3
    , ConfigList() // 4
    , ModelMain(NULL) // 5
    , propParam(nullptr) // 6
    , FileName() // 7
    , FilePath() // 8

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM CONSTRUCTOR
    , QObject(parent) {
    // url for debug
    ModelMain = new KtdAutoCodeTableModel();
    loadFromFile();
}
//--------------------------------------------------------------------
KtdAutoCodeParam::~KtdAutoCodeParam() {
    delete ModelMain;
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DESTRUCTOR

    // clang-format off
    // NameMiddle = ""; // 1
    // NamePrefix = ""; // 2
    // BaseDir = ""; // 3
    // ConfigList = ""; // 4
    ModelMain = NULL; // 5
    // propParam = nullptr; // 6
    // FileName = ""; // 7
    // FilePath = ""; // 8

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
    NameMiddle = iOriginal.NameMiddle; // 1
    NamePrefix = iOriginal.NamePrefix; // 2
    BaseDir = iOriginal.BaseDir; // 3
    ConfigList = iOriginal.ConfigList; // 4
    // ModelMain = iOriginal.ModelMain; // 5
    propParam = iOriginal.propParam; // 6
    FileName = iOriginal.FileName; // 7
    FilePath = iOriginal.FilePath; // 8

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
        QString("{\"FileName\":\"%2\",\"FilePath\":\"%3\"}").arg(FileName).arg(FilePath);
    return json0;
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::loadFromFile(KtinError* err) {
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation);
    QDir    dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/" + KT_APPNAME_KtAutoCode);
    QString fileName = dir.path() + "/" + KT_FILE_KtAutoCode_CONFIG;
    QFile   file(fileName);

    qDebug() << __FUNCTION__ << "About to load config from file " << fileName;

    if (!file.exists()) {
        qDebug() << __FUNCTION__ << fileName << " does not exist";
        // KT_ERROR(err, KtinError::FileNotExists, fileName + " does not exist")
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << __FUNCTION__ << "Error when opening " << fileName;
        KT_ERROR(err, KtinError::IOError, "Error when opening " + fileName)
        return;
    }

    QByteArray data = file.readAll();
    if (file.isOpen()) file.close();

    if (data.isNull() || data.isEmpty()) {
        qDebug() << __FUNCTION__ << "IO error or empty file " << fileName;
        KT_ERROR(err, KtinError::IOError, "IO error or empty file " + fileName)
        return;
    }

    QJsonParseError jsonErr;
    QJsonDocument   doc = QJsonDocument::fromJson(data, &jsonErr);

    if (doc.isNull()) {
        qDebug() << __FUNCTION__ << " Error while loading json document: " << jsonErr.errorString();
        KT_ERROR(err, KtinError::JsonParseError, "Parsing JSON error: " + jsonErr.errorString())
        return;
    }

    if (!doc.isObject()) {
        qDebug() << __FUNCTION__ << " Loaded json document is not object";
        KT_ERROR(err, KtinError::InvalidFileFormat, "Invalid JSON data")
        return;
    }

    // load data into member variables
    NamePrefix = doc.object()[ "NamePrefix" ].toString();
    NameMiddle = doc.object()[ "NameMiddle" ].toString();
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::registerRead() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCodeItf",
                      QSettings::NativeFormat); // open

    FileName = setting.value("FileName").toString();
    FilePath = setting.value("FilePath").toString();
}
//--------------------------------------------------------------------
void KtdAutoCodeParam::registerWrite() {
    KT_DEBUG_FUNCTION_NAME_QT();
    QSettings setting("HKEY_CURRENT_USER\\SOFTWARE\\KuntaiSoft\\KtdAutoCodeItf",
                      QSettings::NativeFormat); // open

    setting.setValue("FileName", FileName);
    setting.setValue("FilePath", FilePath);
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
