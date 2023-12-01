/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAtcPropertyParam.h
 * @version		V1.0
 * @brief		parameter class
 */

#ifndef KtdAtcPropertyParam_H
#define KtdAtcPropertyParam_H

#include <QImage>

// Kt
#include "KtdAutoCodeItf.h"

// TODO 临时：KtmListOfTemp
using KtmListOfTemp = std::vector<int>;

/**
 * @brief Class KtdAtcPropertyParam
 */
class ExportedByKtdAutoCodeItf KtdAtcPropertyParam {

public:
    /** @brief Standard constructors and destructors */
    KtdAtcPropertyParam();
    virtual ~KtdAtcPropertyParam();

    /** @brief Copy constructor and equal operator */
    KtdAtcPropertyParam(const KtdAtcPropertyParam&);
    KtdAtcPropertyParam& operator=(const KtdAtcPropertyParam&);

public:
    /**
     * @brief correct Values
     * @return corrected count
     */
    int correctValues();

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
    // START KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM DECLARATION

    // clang-format off

    // @app Kt Auto Code
    // @version 3.3.3, (2023)

    /**
     * @brief Class Prefix
     * @author Kuntai
     * @date 2023-08-27
     * @id 1
     */
    QString ClassPrefix;

    /**
     * @brief Class Middle
     * @author Kuntai
     * @date 2023-9-1
     * @id 2
     */
    QString ClassMiddle;

    /**
     * @brief Item Suffix
     * @author Kuntai
     * @date 2023-9-1
     * @id 3
     */
    QString ItemSuffix;

    /**
     * @brief AppedFun
     * @author Kuntai
     * @date 2023-9-1
     * @id 4
     */
    QString AppendFun;

    /**
     * @brief Search Str
     * @author Kuntai
     * @date 2023-08-27
     * @id 5
     */
    QString SearchStr;

    /**
     * @brief Replace Str
     * @author Kuntai
     * @date 2023-08-27
     * @id 6
     */
    QString ReplaceStr;

    /**
     * @brief Is Single Suffix
     * @author Kuntai
     * @date 2023-08-27
     * @id 7
     */
    bool IsSingleSuffix;

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAtcPropertyParam PARAM DECLARATION
};

#endif
