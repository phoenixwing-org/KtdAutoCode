/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAutoCodeDelegate.h
 * @version		V1.0
 * @brief		Delegate class for Item process
 */

#ifndef KtdAutoCodeDelegate_H
#define KtdAutoCodeDelegate_H

// std
#include <memory>

// Ktd
#include "KtdAutoCodeParam.h"

// Ktin
#include "KtdAutoCodeItem.h"

class KtdAutoCodeItem;
struct KtinError;

/**
 * @brief delegate class for Item process
 */
class KtdAutoCodeDelegate {
public:
    virtual ~KtdAutoCodeDelegate();

    /**
     * @brief Singleton accessor
     * @return shared pointer
     */
    static std::unique_ptr<KtdAutoCodeDelegate>& getInstance();

private:
    // forbid instantiate directly
    KtdAutoCodeDelegate();

    // disable copy
    KtdAutoCodeDelegate(const KtdAutoCodeDelegate&)            = delete;
    KtdAutoCodeDelegate& operator=(KtdAutoCodeDelegate const&) = delete;

    static std::unique_ptr<KtdAutoCodeDelegate> _instance;
};

#endif
