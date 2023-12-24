/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeFactory.h
 * @version		V1.0
 * @brief		Command class
 */

#ifndef KtdAutoCodeFactory_H
#define KtdAutoCodeFactory_H

// Kt
#include "KtdAutoCodeUI.h"
#include "KtdAutoCodeView.h"
#include "KtdBaseFactory.h"

/**
 * @brief Class KtdAutoCodeFactory
 */
class ExportedByKtdAutoCodeUI KtdAutoCodeFactory : public KtdBaseFactory {
public:
    explicit KtdAutoCodeFactory();
    virtual ~KtdAutoCodeFactory() override;

public:
    /**
     * @brief Create a Command
     *
     * @return KtdBaseCmd*
     */
    static KtdBaseCmd* commandCreate();

    /**
     * @brief Get the Iid object
     *
     * @return QString
     */
    QString getIID() const override;

    /**
     * @brief Create a View object
     *
     * @param opView
     * @return int error code
     */
    int viewCreate(KtdBaseView** ppView) override;

    /**
     * @brief release a View object
     *
     * @param opView
     * @return int error code
     */
    int viewRelease(KtdBaseView** ppView) override;
};

#endif // KtdAutoCodeFactory_H
