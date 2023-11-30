/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeParam.h
 * @version		V1.0
 * @brief		parameter class
 */

#ifndef KtdAutoCodeParam_H
#define KtdAutoCodeParam_H

#include <QImage>
#include <QObject>

// Kt
#include "KtdAtcPropertyParam.h"
#include "KtdAutoCodeDefine.h"
#include "KtmColorBar.h"

/**
 * @brief Class KtdAutoCodeParam
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeParam : public QObject {
    Q_OBJECT;

public:
    /** @brief Standard constructors and destructors */
    KtdAutoCodeParam(QObject* parent = nullptr);
    virtual ~KtdAutoCodeParam();

    /** @brief Copy constructor and equal operator */
    KtdAutoCodeParam(const KtdAutoCodeParam&);
    KtdAutoCodeParam& operator=(const KtdAutoCodeParam&);

public:
    /**
     * @brief create json class
     * @return json string
     */
    QString json() const;

    /**
     * @brief register Read
     *
     */
    void registerRead();

    /**
     * @brief register Write
     *
     */
    void registerWrite();

public:
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DECLARATION

    // clang-format off

    // @app Kt Auto Code
    // @version 3.3.3, (2023)

    /**
     * @brief KtmListOfTemp
     * @author Kevin
     * @date 2023-07-27
     * @id 1
     */
    KtmListOfTemp receiverTable;

    /**
     * @brief Property Param shared pointer
     * @author Kevin
     * @date 2023-10-05
     * @id 2
     */
    KtdAtcPropertyParam_spr propParam;

    /**
     * @brief File Name
     * @author Kevin
     * @date 2022-10-13
     * @id 3
     */
    QString FileName;

    /**
     * @brief File Path
     * @author Kevin
     * @date 2022-10-13
     * @id 4
     */
    QString FilePath;

    /**
     * @brief Is Modified
     * @author Kevin
     * @date 2023-06-19
     * @id 100
     */
    bool isModified;

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam PARAM DECLARATION
};
#endif
