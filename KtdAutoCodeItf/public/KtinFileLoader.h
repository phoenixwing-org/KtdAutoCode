/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinFileLoader.h
 * @version		V1.0
 * @brief		File loader
 */

#ifndef KtinFileLoader_H
#define KtinFileLoader_H

// Qt
#include <QFile>

// Ktd
#include "KtinError.h"
#include "KtinInclude.h"
#include "KtinLoader.h"

/**
 * @brief Loader for loading JSON file from filesystem
 */
class KtinFileLoader : public KtinLoader {
    Q_OBJECT;

public:
    /**
     * @brief constructor
     */
    explicit KtinFileLoader();

    /**
     * @brief destructor
     */
    virtual ~KtinFileLoader();

    /**
     * @brief start the asynchronous load
     * @param filePath file path
     */
    void asyncLoad(const QString& filePath) override;

    /**
     * @brief read the data from the source. Note this function must be called from inside the slot
     * connects with "ready()" signal
     * @return QByteArray
     */
    QByteArray doLoad(KtinError* err) override;

private:
    QFile*  _file{nullptr};
    QString _filePath;
};
#endif
