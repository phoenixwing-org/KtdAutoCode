/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCore.h
 * @version		V1.0
 * @brief		Core class
 */

#ifndef KtdAutoCodeCore_H
#define KtdAutoCodeCore_H

// Qt
#include <QImage>
#include <QList>
#include <QObject>

// Kt
#include "KtaCodeCore.h"
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeItem.h"
#include "KtdAutoCodeParam.h"

struct KtinError;

/**
 * @brief Class KtdAutoCodeCore
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeCore : public KtaCodeCore {

public:
    explicit KtdAutoCodeCore();
    ~KtdAutoCodeCore();

    /** @brief Copy constructor and equal operator */
    KtdAutoCodeCore(const KtdAutoCodeCore&)            = delete;
    KtdAutoCodeCore& operator=(const KtdAutoCodeCore&) = delete;

public:
    /**
     * @brief calculate
     * @return error code
     */
    KtCode calculate();

    /**
     * @brief register Read
     *
     */
    KtCode configOfAppRead();

    /**
     * @brief save the app configurations into the file
     */
    KtCode configOfAppSave(KtinError* err = nullptr);

    /**
     * @brief save the class configurations into the file
     * @return error code
     */
    KtCode configOfClassSave(const QString& filePath, KtinError* err = nullptr);

    /**
     * @brief config from json
     */
    int configToJson(KtString& jsonStr) const override;

    /**
     * @brief checkout the CSV file list
     * @note
     */
    QStringList checkoutCSVFileList();

    /**
     * @brief checkout the file list
     * @param folder_path the folder path
     * @param file_extensions the file extensions
     */
    QStringList checkoutFileList(const QString& folder_path, const QStringList& file_extensions);

    /**
     * @brief checkout the file list
     * @note use the parameter->CurrentFolder
     */
    KtCode checkoutFileList();

    /**
     * @brief copy item
     * @param row copy line
     * @return error code
     */
    KtCode copyItem(int row);

    /**
     * @brief delete item
     * @param row delete line
     * @return error code
     */
    KtCode deleteItem(int row);

    /**
     * @brief Exchange the data of rows and then reset the model
     * @return void
     */
    KtCode exchangeData(int row1 = 0, int row2 = 0);

    /**
     * @brief calculate color table
     * @param isReplace true: replace, false: search
     * @return error code
     */
    KtCode folderFileTextReplace(bool isReplace = false);

    /**
     * @brief insert item
     * @param row insert a line after this line
     * @return error code
     */
    KtCode insert(int row = 0);

    /**
     * @brief paste item
     * @param row paste line
     * @return error code
     */
    KtCode pasteItem(int row);

    /**
     * @brief pretreat
     * @return error code
     */
    KtCode pretreat();

    /**
     * @brief get process message of utf8 format
     */
    inline QString process_message_utf8() const {
        return QString::fromUtf8(process_message());
    };

    /**
     * @brief sort the ID
     * @return error code
     */
    KtCode sort();

public:
    KtdAutoCodeParam_spr parameter; // parameter pointer
};
#endif
