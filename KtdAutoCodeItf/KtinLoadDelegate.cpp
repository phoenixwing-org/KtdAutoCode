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
#include "KtdAutoCodeParam.h"
#include "KtdAutoCodeTableModel.h"
#include "KtinError.h"
#include "KtinFileLoader.h"
#include "KtinLoadDelegate.h"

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
unique_ptr<KtdAutoCodeItem> KtinLoadDelegate::buildItemFromJsonObject(const QJsonObject& jsonObj) {
    // The KtdAutoCodeItemExt seems sufficient for all the possible launching up cases for now.
    // In case new requirement comes, new class can be derived from KtdAutoCodeItem and instantiated
    // here. The selection of the derived classes may based on the value of "type" from the JSON
    // object.
    auto item = make_unique<KtdAutoCodeItemExt>();

    QJsonValue jsonValue;

    // --- mandatory attributes
    item->ID           = jsonObj[ "ID" ].toString();
    item->Name         = jsonObj[ "Name" ].toString();
    item->NameSuffix   = jsonObj[ "NameSuffix" ].toString();
    item->ParamString  = jsonObj[ "ParamString" ].toString();
    item->DataType     = jsonObj[ "DataType" ].toString();
    item->TCKind       = jsonObj[ "TCKind" ].toString();
    item->DefaultValue = jsonObj[ "DefaultValue" ].toString();
    item->IsParamDlg   = jsonObj[ "IsParamDlg" ].toInt();
    item->Unit         = jsonObj[ "Unit" ].toString();
    item->Author       = jsonObj[ "Author" ].toString();
    item->Component    = jsonObj[ "Component" ].toString();
    item->CreateDate   = jsonObj[ "CreateDate" ].toString();
    item->Notes        = jsonObj[ "Notes" ].toString();

    return item;
}
//------------------------------------------------
void KtinLoadDelegate::fetchDataFromExternalSource(const QString& filePath, KtinError* err) {
    // start the loading
    _itemsSwap.clear();
    _loader->asyncLoad(filePath);
}
//------------------------------------------------
bool KtinLoadDelegate::loadItemData() {
    KtinError  err;
    QByteArray data = _loader->doLoad(&err);

    if (err.error != KtinError::Error::NoError) {
        emit error(err.errorString());
        return false;
    }

    // parse json content
    QJsonParseError jsonErr;
    QJsonDocument   doc = QJsonDocument::fromJson(data, &jsonErr);

    if (doc.isNull()) {
        qDebug() << __FUNCTION__ << " Error while loading json document: " << jsonErr.errorString();
        KT_ERROR(&err, KtinError::JsonParseError, "Parsing JSON error: " + jsonErr.errorString())
        emit error(err.errorString());
        return false;
    }

    if (!doc.isObject()) {
        qDebug() << __FUNCTION__ << " Loaded json document is not object";
        KT_ERROR(&err, KtinError::InvalidFileFormat, "Invalid JSON data")
        emit error(err.errorString());
        return false;
    }

    QJsonObject rootObj = doc.object();
    if (rootObj.isEmpty()) {
        qDebug() << __FUNCTION__ << " Empty json root object";
        return true;
    }

    // load KtdAutoCodeItems
    QJsonValue cfgs = rootObj[ "configurations" ];
    if (cfgs.isUndefined()) {
        KT_ERROR(&err, KtinError::InvalidFileFormat, "\"configurations\" not found")
        emit error(err.errorString());
        return false;
    }

    if (!cfgs.isArray()) {
        KT_ERROR(&err, KtinError::InvalidFileFormat,
                 "\"configurations\" is not found or is not defined as array")
        emit error(err.errorString());
        return false;
    }

    QJsonArray itemArray = cfgs.toArray();
    for (int i = 0; i < itemArray.size(); i++) {
        if (itemArray.at(i).isObject()) {
            auto lch = KtinLoadDelegate::buildItemFromJsonObject(itemArray[ i ].toObject());
            if (nullptr != lch && lch->isValid()) {
                qDebug() << __FUNCTION__ << "item loaded: " << lch->Name;
                _itemsSwap.emplace_back(move(lch));
            }
        }
        else {
            qDebug() << __FUNCTION__ << "Entry " << i
                     << " in \"configurations\" is not JSON object";
        }
    }

    return true;
}
//------------------------------------------------
void KtinLoadDelegate::loadModelFromSwap(KtdAutoCodeTableModel* model) {
    for (auto&& lch : _itemsSwap) {
        model->getModelBackend().emplace_back(move(lch));
    }
    _itemsSwap.clear();
}
//------------------------------------------------
void KtinLoadDelegate::onError(const QString& errStr) {
    emit error(errStr);
}
//------------------------------------------------
void KtinLoadDelegate::onReady() {

    loadItemData();
    emit done();
}
