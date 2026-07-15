/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinLoadDelegate.cpp
 */

// std
#include <memory>

// Qt
#include <QFile>
#include <QFileDevice>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>

// Kt
#include "KtdAutoCodeItemExt.h"
#include "public/KtdAutoCodeParam.h"
#include "public/KtdAutoCodeTableModel.h"
#include "public/KtinError.h"
#include "public/KtinFileLoader.h"
#include "public/KtinLoadDelegate.h"

// Kt inside
#include "KtinInclude.h"
#include "KtinLoadDelegate.h"

using namespace std;
using namespace KevinCAAParamColID; // 枚举的空间

unique_ptr<KtinLoadDelegate> KtinLoadDelegate::_instance{nullptr};

std::map<QString, int> kt_MapOfKtdAutoCodeItemKey;

//------------------------------------------------
KtinLoadDelegate::KtinLoadDelegate() {
    // Can be replaced with other possible implementation of KtinLoader in the future
    _loader = make_unique<KtinFileLoader>();
    initialMap();

    connect(_loader.get(), SIGNAL(ready()), this, SLOT(onReady()));
    connect(_loader.get(), SIGNAL(error(QString)), this, SLOT(onError(QString)));
}
//------------------------------------------------
KtinLoadDelegate::~KtinLoadDelegate() {
    disconnect(_loader.get(), SIGNAL(ready()), this, SLOT(onReady()));
    disconnect(_loader.get(), SIGNAL(error(QString)), this, SLOT(onError(QString)));
}
//------------------------------------------------
unique_ptr<KtinLoadDelegate>& KtinLoadDelegate::getInstance() {
    if (nullptr == _instance) {
        _instance.reset(new KtinLoadDelegate());
    }
    return _instance;
}
//------------------------------------------------
KtCode KtinLoadDelegate::emplace_back(KtdAutoCodeItem_upr& item) {
    if (nullptr != item && item->isValid()) {
        _itemsSwap.emplace_back(move(item));
        return KT_S_OK;
    }
    return KT_E_FAIL;
}
//------------------------------------------------
KtCode KtinLoadDelegate::fetchData(const QString& filePath, KtinError* error) {
    // 获取文件后缀
    QString fileExtension = QFileInfo(filePath).suffix().toLower();

    // qDebug() << "文件后缀: " << fileExtension;
    if (fileExtension == "csv") {
        return fetchDataCsv(filePath, error);
    }
    else if (fileExtension == "json") {
        return fetchDataJson(filePath, error);
    }
    else {
        fetchDataJson("", error);
    }
    return KT_E_INVALIDARG;
}
//------------------------------------------------
KtCode KtinLoadDelegate::fetchDataCsv(const QString& filePath, KtinError* err) {
    qDebug() << "KtinLoadDelegate::fetchDataCsv" << filePath;
    // start the loading
    _itemsSwap.clear();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("Cannot open file for reading.");
        return 1;
    }

    QString line;
    while (!file.atEnd()) {
        line = file.readLine();
        if (line.isEmpty()) continue;

        qDebug() << line;
        auto item = parseCsvLine(line.split(','));
        emplace_back(item);
    }

    file.close();

    emit done();
    return 0;
}
//------------------------------------------------
KtCode KtinLoadDelegate::fetchDataJson(const QString& filePath, KtinError* err) {
    // start the loading
    _itemsSwap.clear();
    _loader->asyncLoad(filePath);
    return 0;
}
//------------------------------------------------
void KtinLoadDelegate::initialMap() {
    // 批量设定map
    kt_MapOfKtdAutoCodeItemKey[ "NameSuffix" ]     = ColID::NameSuffix;     // 1
    kt_MapOfKtdAutoCodeItemKey[ "ID" ]             = ColID::ID;             // 2
    kt_MapOfKtdAutoCodeItemKey[ "Name" ]           = ColID::Name;           // 3
    kt_MapOfKtdAutoCodeItemKey[ "ParamString" ]    = ColID::ParamString;    // 4
    kt_MapOfKtdAutoCodeItemKey[ "DataType" ]       = ColID::DataType;       // 5
    kt_MapOfKtdAutoCodeItemKey[ "TCKind" ]         = ColID::TCKind;         // 6
    kt_MapOfKtdAutoCodeItemKey[ "DefaultValue" ]   = ColID::DefaultValue;   // 7
    kt_MapOfKtdAutoCodeItemKey[ "CATAttrInOut" ]   = ColID::CATAttrInOut;   // 8
    kt_MapOfKtdAutoCodeItemKey[ "IsList" ]         = ColID::IsList;         // 9
    kt_MapOfKtdAutoCodeItemKey[ "IsOnTree" ]       = ColID::IsOnTree;       // 10
    kt_MapOfKtdAutoCodeItemKey[ "Component" ]      = ColID::Component;      // 11
    kt_MapOfKtdAutoCodeItemKey[ "ComponentCount" ] = ColID::ComponentCount; // 12
    kt_MapOfKtdAutoCodeItemKey[ "IsParamDlg" ]     = ColID::IsParamDlg;     // 13
    kt_MapOfKtdAutoCodeItemKey[ "Unit" ]           = ColID::Unit;           // 14
    kt_MapOfKtdAutoCodeItemKey[ "Author" ]         = ColID::Author;         // 15
    kt_MapOfKtdAutoCodeItemKey[ "CreateDate" ]     = ColID::CreateDate;     // 16
    kt_MapOfKtdAutoCodeItemKey[ "Notes" ]          = ColID::Notes;          // 17
}
//------------------------------------------------
KtCode KtinLoadDelegate::loadDataJson() {
    KtinError  err;
    QByteArray data = _loader->doLoad(&err);

    if (err.error != KtinError::Error::NoError) {
        emit error(err.errorString());
        return KT_E_FAIL;
    }

    // parse json content
    QJsonParseError jsonErr;
    QJsonDocument   doc = QJsonDocument::fromJson(data, &jsonErr);

    if (doc.isNull()) {
        qDebug() << __FUNCTION__ << " Error while loading json document: " << jsonErr.errorString();
        KT_ERROR(&err, KtinError::JsonParseError, "Parsing JSON error: " + jsonErr.errorString())
        emit error(err.errorString());
        return KT_E_FAIL;
    }

    if (!doc.isObject()) {
        qDebug() << __FUNCTION__ << " Loaded json document is not object";
        KT_ERROR(&err, KtinError::InvalidFileFormat, "Invalid JSON data")
        emit error(err.errorString());
        return KT_E_FAIL;
    }

    QJsonObject jsRoot = doc.object();
    if (jsRoot.isEmpty()) {
        qDebug() << __FUNCTION__ << " Empty json root object";
        return 0;
    }

    // 读取根到配置
    _paramSwap.AppendFunction = jsRoot[ "AppendFunction" ].toString();
    _paramSwap.NameMiddle     = jsRoot[ "NameMiddle" ].toString();
    _paramSwap.NamePrefix     = jsRoot[ "NamePrefix" ].toString();
    _paramSwap.NameSpace      = jsRoot[ "NameSpace" ].toString();

    if (jsRoot.contains("configurations")) {
        // load KtdAutoCodeItems
        QJsonValue cfgs = jsRoot[ "configurations" ];
        if (cfgs.isUndefined()) return 0;

        if (!cfgs.isArray()) {
            KT_ERROR(&err, KtinError::InvalidFileFormat,
                     "\"configurations\" is not found or is not defined as array")
            emit error(err.errorString());
            return KT_E_FAIL;
        }

        // 读取类到成员配置表
        QJsonArray itemArray = cfgs.toArray();
        for (int i = 0; i < itemArray.size(); i++) {
            if (itemArray.at(i).isObject()) {
                // 解析json列表
                auto item = KtinLoadDelegate::parseJsonItem(itemArray[ i ].toObject());
                emplace_back(item); // append
            }
            else {
                qDebug() << __FUNCTION__ << i << " in \"configurations\" is not JSON object";
            }
        }
    }
    else if (jsRoot.contains("headers") && jsRoot.contains("data")) {
        // 读取headers
        QJsonArray  headersArray = jsRoot[ "headers" ].toArray();
        QStringList headers;
        for (const QJsonValue& header : headersArray) {
            headers.append(header.toString());
        }

        // 读取data
        QJsonArray dataArray = jsRoot[ "data" ].toArray();
        for (const QJsonValue& dataItem : dataArray) {
            QJsonArray itemArray = dataItem.toArray();
            // 创建临时的QJsonObject来存储子项
            QJsonObject itemObj;
            for (int i = 0; i < itemArray.size() && i < headers.size(); ++i) {
                if (headers.at(i) == "ComponentCount" || headers.at(i) == "ID" ||
                    headers.at(i) == "IsList" || headers.at(i) == "IsOnTree" ||
                    headers.at(i) == "IsParamDlg") {
                    itemObj[ headers.at(i) ] = itemArray.at(i).toInt(); // 整型
                }
                else {
                    itemObj[ headers.at(i) ] = itemArray.at(i).toString(); // 字符串
                }
            }
            // 添加到_itemsSwap
            auto item = KtinLoadDelegate::parseJsonItem(itemObj);
            emplace_back(item); // append
        }

        return 0;
    }

    return 0;
}
//------------------------------------------------
void KtinLoadDelegate::loadModelFromSwap(KtdAutoCodeTableModel* model) {
    for (auto&& item : _itemsSwap) {
        model->getModelBackend().emplace_back(move(item));
    }
    _itemsSwap.clear();
}
//------------------------------------------------
void KtinLoadDelegate::loadFromSwap(KtdAutoCodeParam_spr param) {
    if (!param) return;
    // model单独加载

    param->NamePrefix     = _paramSwap.NamePrefix;
    param->NameMiddle     = _paramSwap.NameMiddle;
    param->AppendFunction = _paramSwap.AppendFunction;
    param->NamePrefix     = _paramSwap.NamePrefix;
}
//------------------------------------------------
void KtinLoadDelegate::onError(const QString& errStr) {
    emit error(errStr);
}
//------------------------------------------------
void KtinLoadDelegate::onReady() {

    loadDataJson();
    emit done();
}
//--------------------------------------------------------------------
KtdAutoCodeItem_upr KtinLoadDelegate::parseCsvLine(QStringList& listStr) {
    int recordCount = listStr.size();
    if (recordCount < 2) return nullptr;
    QString title = listStr[ 0 ].trimmed();
    if (listStr[ 0 ] == "NameSuffix") {
        _fileValid = true;
        return nullptr; // 第一行
    }
    if (!_fileValid) return nullptr; // 文件不正确，没有文件头

    // $NamePrefix,Ktd,the prefix
    // $NameMiddle,AutoCode,the middle name
    // $NameSpace,Kt,$Name Space
    if (title == "$NamePrefix") {
        _paramSwap.NamePrefix = listStr[ 1 ].trimmed();
    }
    else if (title == "$NameMiddle") {
        _paramSwap.NameMiddle = listStr[ 1 ].trimmed();
    }
    else if (title == "$NameSpace") {
        _paramSwap.NameSpace = listStr[ 1 ].trimmed();
    }
    else if (title == "$AppendFunction") {
        _paramSwap.AppendFunction = listStr[ 1 ].trimmed();
    }
    else if (recordCount >= KtdAutoCodeItemColCount) {

        auto item = std::make_unique<KtdAutoCodeItemExt>(); // 新建一个扩展类指针

        // 循环加入
        for (int i = 0; i < KtdAutoCodeItemColCount; i++) {
            item->setValue(listStr[ i ], i);
        }

        return item;
    }
    return nullptr;
}
//------------------------------------------------
KtdAutoCodeItem_upr KtinLoadDelegate::parseJsonItem(const QJsonObject& obj) {
    // The KtdAutoCodeItemExt seems sufficient for all the possible Item up cases for now.
    // In case new requirement comes, new class can be derived from KtdAutoCodeItem and
    // instantiated here. The selection of the derived classes may based on the value of "type"
    // from the JSON object.

    auto item = make_unique<KtdAutoCodeItemExt>(); // 新建一个扩展类指针

    std::map<QString, int>::iterator iter;

    // 使用foreach循环遍历QJsonObject中的所有键值对
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        // qDebug() << "Key: " << it.key() << ", Value: " << it.value();
        iter = kt_MapOfKtdAutoCodeItemKey.find(it.key());
        if (iter == kt_MapOfKtdAutoCodeItemKey.end()) continue;

        if (it.value().isString()) {
            item->setValue(it.value().toString(), iter->second);
        }
        else if (it.value().isDouble()) {
            // double视为整数处理
            item->setValue(QString::number(it.value().toInt()), iter->second);
        }
    }

    return item;
}
