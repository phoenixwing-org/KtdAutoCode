/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinLoadDelegate.h
 * @version		V1.0
 * @brief		Core class
 */

#ifndef KtinLoadDelegate_H
#define KtinLoadDelegate_H

// std
#include <memory>
#include <vector>

// Qt
#include <QJsonObject>
#include <QObject>

#include "KtCode.h"
#include "KtdAutoCodeParam.h"

// pre-delcare
class KtdAutoCodeItem;
class KtinLoader;
class KtdAutoCodeTableModel;
struct KtinError;

// Ktd
#include "KtdAutoCodeDefine.h"

/**
 * @brief Delegate class for loading data from different data sources
 * Two steps data loading
 * 1. fetch data from external source
 *    loader -> swap
 * 2. load model from swap (should be called from inside the model for triggering signal
 * properly) swap -> model
 */
class ExportedByKtdAutoCodeItf KtinLoadDelegate : public QObject {
    Q_OBJECT;

public:
    virtual ~KtinLoadDelegate();

private:
    // forbid instantiate directly
    KtinLoadDelegate();

    // disable copy
    KtinLoadDelegate(const KtinLoadDelegate&)            = delete;
    KtinLoadDelegate& operator=(KtinLoadDelegate const&) = delete;

public:
    /**
     * @brief Singleton accessor
     * @return shared pointer
     */
    static std::unique_ptr<KtinLoadDelegate>& getInstance();

    /**
     * @brief fetch data from auto source, data will be stored in local swap
     * @param filePath file to be loaded
     * @param error
     */
    KtCode fetchData(const QString& filePath, KtinError* error);

    /**
     * @brief fetch data from csv source, data will be stored in local swap
     * @param filePath file to be loaded
     * @param error
     */
    KtCode fetchDataCsv(const QString& filePath, KtinError* error);

    /**
     * @brief fetch data from json source, data will be stored in local swap
     * @param filePath file to be loaded
     * @param error
     */
    KtCode fetchDataJson(const QString& filePath, KtinError* error);

    // @nodoc
    static void initialMap();

    /**
     * @brief load the data from swap to the KtdAutoCodeParam.
     * Should be called after 'done' is received
     * @param KtdAutoCodeTableModel
     */
    void loadFromSwap(KtdAutoCodeParam_spr param);

    /**
     * @brief load the data from swap to the KtdAutoCodeItem model. Should be called after 'done' is
     * received
     * @param KtdAutoCodeTableModel
     */
    void loadModelFromSwap(KtdAutoCodeTableModel* model);

signals:
    /**
     * @brief emit when load is done
     */
    void done();

    /**
     * @brief emit when error occurs during loading
     */
    void error(const QString& errStr);

protected slots:
    /**
     * @brief handle the 'ready' signal emitted by loader
     */
    void onReady();

    /**
     * @brief handle the 'error' signal emitted by loader
     */
    void onError(const QString& errStr);

private:
    // @nodoc
    KtCode emplace_back(std::unique_ptr<KtdAutoCodeItem>& item);

    /**
     * @brief load the Json Data
     * @return success or fail
     */
    KtCode loadDataJson();

    // @nodoc
    std::unique_ptr<KtdAutoCodeItem> parseCsvLine(QStringList& listStr);

    /**
     * @brief A simple factory function to parse a JSON object and return a new created
     * KtdAutoCodeItem
     *
     * @param QJsonObject
     * @return unique_ptr<KtdAutoCodeItem>
     */
    static std::unique_ptr<KtdAutoCodeItem> parseJsonItem(const QJsonObject& jsonObj);

private:
    static std::unique_ptr<KtinLoadDelegate> _instance;
    std::unique_ptr<KtinLoader>              _loader{nullptr};

    std::vector<std::unique_ptr<KtdAutoCodeItem>> _itemsSwap{};
    KtdAutoCodeParam                              _paramSwap;
    bool                                          _fileValid{false};
};
#endif
