/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeItemExt.h
 * @version		V1.0
 * @brief		Model definition of all the managed Kt KtdAutoCodeItems
 */

#ifndef KtdAutoCodeItemExt_H
#define KtdAutoCodeItemExt_H

// std
#include <memory>
#include <vector>

// Qt
#include <QString>
#include <QStringList>

// Ktd
#include "KtdAutoCodeItem.h"

/**
 * @brief Represents the KtdAutoCodeItemExt plugin or main application
 */
class KtdAutoCodeItemExt : public KtdAutoCodeItem {
public:
    explicit KtdAutoCodeItemExt() {
        _isValid = true;
    };
    virtual ~KtdAutoCodeItemExt(){};

    /**
     * @brief Override the command() in the interface
     * @return full command for debugging use
     */
    inline QString command() const override;
};

//--------------------------------------------------------------------
QString KtdAutoCodeItemExt::command() const {
    // TODO your code
    return "";
};
#endif
