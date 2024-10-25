/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCmd.h
 * @version		V1.0
 * @brief		Command class
 */

#ifndef KtdAutoCodeCmd_H
#define KtdAutoCodeCmd_H

// Qt
#include <QList>

// Kt
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeUI.h"
#include "KtdBaseCmd.h"

/**
 * @brief Class KtdAutoCodeCmd
 */
class ExportedByKtdAutoCodeUI KtdAutoCodeCmd : public KtdBaseCmd {
    Q_OBJECT;
    Q_DISABLE_COPY(KtdAutoCodeCmd);

public:
    explicit KtdAutoCodeCmd(QObject* parent = nullptr);
    ~KtdAutoCodeCmd() override;

signals:
    /**
     * @brief data changed
     * @param
     * @return void
     */
    void dataTableChanged();

    /**
     * @brief Emit when error is detected
     * @param errString error information
     * @return void
     */
    void errorDetected(const QString& errString);

    /**
     * @brief send searchReplace
     * @param
     * @return void
     */
    void searchReplace();

    /**
     * @brief emit action signal
     * @param iid action iid
     * @param value extend value
     * @return int
     */
    int sendAction(const QString& iid, const QString& value = "");

    /**
     * @brief send Direction
     *
     * @param direction 0:up -1:down
     * @return void
     */
    void sendDirection(int direction);

    /**
     * @brief send insert item
     *
     * @return void
     */
    void sendInsertItem();

    /**
     * @brief send output clear
     *
     * @return void
     */
    void sendOutputClear();

    /**
     * @brief send output copy
     *
     * @return void
     */
    void sendOutputCopy();

    /**
     * @brief send output paste
     *
     * @return void
     */
    void sendOutputPaste();

    /**
     * @brief send output string
     *
     * @return void
     */
    void sendOutputStr(const QString& outputStr);

    /**
     * @brief Emit when footer is need to update
     * @param footerStr footer information
     * @return void
     */
    void sendUpdateFooter(const QString& footerStr);

public:
    /**
     * @brief Build Dialog
     *
     * @param parent QWidget parent
     * @return int error code. only can bind once
     */
    int buildDialog(QWidget* parent = nullptr) override;

    /**
     * @brief Get the Iid object
     *
     * @return QString
     */
    QString getIID() const override;

    /**
     * @brief judge If Save
     *
     * @return void
     */
    KtCode judgeIfConvert();

    /**
     * @brief judge If Save
     *
     * @param clearIfNotSave clear if not save
     * @return void
     */
    KtCode judgeIfSave(bool clearIfNotSave);

public slots:

    /**
     * @brief treat action
     * @param iid action iid
     * @param value extend value
     * @return int
     */
    virtual int onAction(const QString& iid, const QString& value = "") override;

    /**
     * @brief apply
     *
     * @return int error code
     */
    int onApply();

    /**
     * @brief apply all
     *
     * @return int error code
     */
    int onApplyAll();

    /**
     * @brief paste item
     *
     * @return int error code
     */
    int onClone();

    /**
     * @brief copy item
     *
     * @return int error code
     */
    int onConvertFiles();

    /**
     * @brief copy item
     *
     * @return int error code
     */
    int onCopy();

    /**
     * @brief delete item
     *
     * @return int error code
     */
    int onDelete();

    /**
     * @brief insert item
     *
     * @return int error code
     */
    int onInsert();

    /**
     * @brief load config file
     *
     * @return int 0:load success -1:load failed
     */
    int onLoadConfig();

    /**
     * @brief load Model Data
     *
     * @param filePath  the path of load file
     * @return int 0:load success -1:load failed
     */
    int onLoadModelFile(const QString& filePath);

    /**
     * @brief move Table Items
     *
     * @param direction 0:up -1:down
     * @return int 0:success -1:failed
     */
    int onMoveTableItems(int direction);

    /**
     * @brief on Open Folder
     *
     * @return int 0:load success -1:load failed
     */
    int onOpenCurrentFolder();

    /**
     * @brief on Open File
     *
     * @return int 0:load success -1:load failed
     */
    int onOpenCurrentFile();

    /**
     * @brief open config file
     *
     * @return int error code
     */
    int onOpen();

    /**
     * @brief Open Website
     */
    int onOpenWebsite();

    /**
     * @brief open config file
     *
     * @return int error code
     */
    int onOutputClear();

    /**
     * @brief open config file
     *
     * @return int error code
     */
    int onOutputCopy();

    /**
     * @brief open config file
     *
     * @return int error code
     */
    int onOutputPaste();

    /**
     * @brief replace string
     * @param isReplace true:replace false:search
     * @return int error code
     */
    int onReplace(bool isReplace);

    /**
     * @brief save class config
     *
     * @return int error code
     */
    int onSave();

    /**
     * @brief
     *
     * @return show or hide activity bar
     */
    void onShowPrimarySideBar();

    /**
     * @brief on Show Dialog VB
     */
    int onShowDialog(int type);

    /**
     * @brief sort the ID
     *
     * @return int error code
     */
    int onSort();

    /**
     * @brief update the model contents after receiving the 'done' signal from the load delegate
     * @return void
     */
    void onUpdateModel();

private:
    KtdAutoCodeCore_spr  core;      // core inside
    KtdAutoCodeParam_spr parameter; // parameter inside
    KtdAutoCodeView*     dialog;    // dialog inside
};
#endif
