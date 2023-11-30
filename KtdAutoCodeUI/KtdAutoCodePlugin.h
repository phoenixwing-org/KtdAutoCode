/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodePlugin.h
 * @brief       Auto Code document register
 */
#ifndef KtdAutoCodePlugin_H
#define KtdAutoCodePlugin_H

// Qt
#include <QObject>

// Kt
#include "KtdAutoCodeUI.h"
#include "KtdBasePlugin.h"


/**
 * @brief iid for KtdAutoCode
 */
#define IID_PLUGIN_KtdAutoCode "cn.kuntai.plugin.KtdAutoCode"

/**
 * @brief Text document Register
 */
class ExportedByKtdAutoCodeUI KtdAutoCodePlugin : public QObject, public KtdBasePlugin {
    Q_OBJECT;
    Q_INTERFACES(KtdBasePlugin);
    Q_PLUGIN_METADATA(IID IID_PLUGIN_KtdBasePlugin FILE "../config/KtdAutoCode.plugin.json");

public:
    explicit KtdAutoCodePlugin(); // @nodoc
    virtual ~KtdAutoCodePlugin(); // @nodoc
public:
    /**
     * @brief get iid
     */
    virtual KtString getIID() const override;

    /**
     * @brief register Actions
     * @return count of register
     */
    virtual int registerActions();

    /**
     * @brief register Plugin
     * @return error code
     */
    virtual KtCode registerPlugin();
};

#endif
