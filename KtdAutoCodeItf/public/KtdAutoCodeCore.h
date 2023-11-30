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
#include <QObject>

// Kt
#include "KtdAutoCodeDefine.h"

class KtdAutoCodeParam;

/**
 * @brief Class KtdAutoCodeCore
 */
class ExportedByKtdAutoCodeItf KtdAutoCodeCore {
    Q_DISABLE_COPY(KtdAutoCodeCore);

public:
    explicit KtdAutoCodeCore();
    ~KtdAutoCodeCore();

public:
    /**
     * @brief calculate
     * @return error code
     */
    KtCode calculate();

    /**
     * @brief calculate color table
     * @return error code
     */
    KtCode calculateColorTable();

    /**
     * @brief parse file to KtmListOfTemp data
     * @return error code
     */
    KtCode parseFileToData();

    /**
     * @brief pretreat
     * @return error code
     */
    KtCode pretreat();

public:
    KtdAutoCodeParam_spr parameter; // parameter pointer

private:
    KtCode _pretreat; // pretreat
};
#endif
