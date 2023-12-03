/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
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

#define KT_FILE_KtAutoCode_DATA "KtFileItem.json"

/**
 * @brief Loader for loading JSON file from filesystem
 */
class KtinFileLoader : public KtinLoader {
    Q_OBJECT;

public:
    /**
     * @brief constructor
     */
    explicit KtinFileLoader(QString fileName = KT_FILE_KtAutoCode_DATA);

    /**
     * @brief destructor
     */
    virtual ~KtinFileLoader();

    /**
     * @brief start the asynchronous load
     * @param param
     */
    void asyncLoad(const KtdAutoCodeParam* param) override;

    /**
     * @brief read the data from the source. Note this function must be called from inside the slot
     * connects with "ready()" signal
     * @return QByteArray
     */
    QByteArray doLoad(KtinError* err) override;

private:
    QFile*  _file{nullptr};
    QString _fileName;
};
#endif
