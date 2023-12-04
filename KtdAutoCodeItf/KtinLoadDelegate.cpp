/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtinLoadDelegate.cpp
 */

// std
#include <memory>

// Qt
#include <QFile>
#include <QFileDevice>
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

using namespace std;

unique_ptr<KtinLoadDelegate> KtinLoadDelegate::_instance{nullptr};
//------------------------------------------------
KtinLoadDelegate::KtinLoadDelegate() {
    // Can be replaced with other possible implementation of KtinLoader in the future
    _loader = make_unique<KtinFileLoader>();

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
KtCode KtinLoadDelegate::fetchDataCsv(const QString& filePath, KtinError* err) {
    qDebug() << "KtinLoadDelegate::fetchDataCsv"<< filePath;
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

        qDebug() <<   line;
        auto item = parseItemCsv(line.split(','));
        emplace_back(item);
    }

    file.close();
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

    QJsonObject rootObj = doc.object();
    if (rootObj.isEmpty()) {
        qDebug() << __FUNCTION__ << " Empty json root object";
        return 0;
    }

    // load KtdAutoCodeItems
    QJsonValue cfgs = rootObj[ "configurations" ];
    if (cfgs.isUndefined()) {
        KT_ERROR(&err, KtinError::InvalidFileFormat, "\"configurations\" not found")
        emit error(err.errorString());
        return KT_E_FAIL;
    }

    if (!cfgs.isArray()) {
        KT_ERROR(&err, KtinError::InvalidFileFormat,
                 "\"configurations\" is not found or is not defined as array")
        emit error(err.errorString());
        return KT_E_FAIL;
    }

    QJsonArray itemArray = cfgs.toArray();
    for (int i = 0; i < itemArray.size(); i++) {
        if (itemArray.at(i).isObject()) {
            auto item = KtinLoadDelegate::parseItemJson(itemArray[ i ].toObject());
            emplace_back(item);
        }
        else {
            qDebug() << __FUNCTION__ << "Entry " << i
                     << " in \"configurations\" is not JSON object";
        }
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
void KtinLoadDelegate::onError(const QString& errStr) {
    emit error(errStr);
}
//------------------------------------------------
void KtinLoadDelegate::onReady() {

    loadDataJson();
    emit done();
}
//--------------------------------------------------------------------
KtdAutoCodeItem_upr KtinLoadDelegate::parseItemCsv(QStringList& listStr) {
    int recordCount = listStr.size();
    if (recordCount < 2) return nullptr;
    if (recordCount >= 17) {

        auto item            = std::make_unique<KtdAutoCodeItem>();
        item->NameSuffix     = listStr[ 0 ].trimmed();
        item->ID             = listStr[ 1 ].toInt();
        item->Name           = listStr[ 2 ].trimmed();
        item->ParamString    = listStr[ 3 ].trimmed();
        item->DataType       = listStr[ 4 ].trimmed();
        item->TCKind         = listStr[ 5 ].trimmed();
        item->DefaultValue   = listStr[ 6 ].trimmed();
        item->CATAttrInOut   = listStr[ 7 ].trimmed();
        item->IsList         = listStr[ 8 ].toInt();
        item->IsOnTree       = listStr[ 9 ].toInt();
        item->Component      = listStr[ 10 ].trimmed();
        item->ComponentCount = listStr[ 11 ].toInt();
        item->IsParamDlg     = listStr[ 12 ].toInt();
        item->Unit           = listStr[ 13 ].trimmed();
        item->Author         = listStr[ 14 ].trimmed();
        item->CreateDate     = listStr[ 15 ].trimmed();
        item->Notes          = listStr[ 16 ].trimmed(); 
         //item->_isValid = true;
        return item;
    }
    else if (recordCount >= 2) {
        // $NamePrefix,Ktd,the prefix
        // $NameMiddle,AutoCode,the middle name
        // $NameSpace,Kt,$Name Space
        KtdAutoCodeParam param;
        QString          title = listStr[ 0 ].trimmed();
        if (title == "$NamePrefix") {
            param.NamePrefix = listStr[ 1 ].trimmed();
        }
        else if (title == "$NameMiddle") {
            param.NameMiddle = listStr[ 1 ].trimmed();
        }
        else if (title == "$NameSpace") {
            param.NameSpace = listStr[ 1 ].trimmed();
        }
        else if (title == "$AppendFunction") {
            param.AppendFunction = listStr[ 1 ].trimmed();
        }
    }
    return nullptr;
}
//------------------------------------------------
KtdAutoCodeItem_upr KtinLoadDelegate::parseItemJson(const QJsonObject& jsonObj) {
    // The KtdAutoCodeItemExt seems sufficient for all the possible launching up cases for now.
    // In case new requirement comes, new class can be derived from KtdAutoCodeItem and instantiated
    // here. The selection of the derived classes may based on the value of "type" from the JSON
    // object.
    auto item = make_unique<KtdAutoCodeItemExt>();

    QJsonValue jsonValue;

    // --- mandatory attributes
    item->ID             = jsonObj[ "ID" ].toString();
    item->Name           = jsonObj[ "Name" ].toString();
    item->NameSuffix     = jsonObj[ "NameSuffix" ].toString();
    item->ParamString    = jsonObj[ "ParamString" ].toString();
    item->DataType       = jsonObj[ "DataType" ].toString();
    item->TCKind         = jsonObj[ "TCKind" ].toString();
    item->DefaultValue   = jsonObj[ "DefaultValue" ].toString();
    item->IsParamDlg     = jsonObj[ "IsParamDlg" ].toInt();
    item->Unit           = jsonObj[ "Unit" ].toString();
    item->Author         = jsonObj[ "Author" ].toString();
    item->Component      = jsonObj[ "Component" ].toString();
    item->ComponentCount = jsonObj[ "ComponentCount" ].toString().toInt();
    item->CreateDate     = jsonObj[ "CreateDate" ].toString();
    item->Notes          = jsonObj[ "Notes" ].toString();

    return item;
}