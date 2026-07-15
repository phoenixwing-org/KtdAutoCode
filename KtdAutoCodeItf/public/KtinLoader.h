/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinLoader.h
 * @version		V1.0
 * @brief		Abstract loader interface of the JSON definition of the KtdAutoCodeItems
 */

#ifndef KtinLoader_H
#define KtinLoader_H

// Qt
#include <QByteArray>
#include <QJsonObject>
#include <QObject>

// Ktd
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeParam.h"
#include "KtinError.h"

/**
 * @brief Interface class of all the loader
 */
class ExportedByKtdAutoCodeItf KtinLoader : public QObject {
    Q_OBJECT;
    Q_DISABLE_COPY(KtinLoader);

public:
    /**
     * @brief constructor
     */
    explicit KtinLoader(){};

    /**
     * @brief destructor
     */
    virtual ~KtinLoader(){};

    /**
     * @brief start the asynchronous load
     * @param filePath file path
     */
    virtual void asyncLoad(const QString& filePath) = 0;

    /**
     * @brief read the data from the source. Note this function must be called from inside the slot
     * connects with "ready()" signal
     * @return QByteArray
     */
    virtual QByteArray doLoad(KtinError* err) = 0;

signals:
    /**
     * @brief signal emitted when data is ready for load
     */
    void ready();

    /**
     * @brief signal emitted when error occurs
     */
    void error(const QString& errorString);
};
#endif
