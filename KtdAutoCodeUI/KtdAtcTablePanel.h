/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAtcTablePanel.h
 * @version		V1.0
 * @brief		Ktd Panel Table Display
 */
#ifndef KtdAtcTablePanel_H
#define KtdAtcTablePanel_H

// Ktw
#include "KtCode.h"
#include "KtdAutoCodeCore.h"
#include "KtwBasePanel.h"

// Ktd
#include "KtdAutoCodeDefine.h"

// qt
#include <QLabel>

class QVBoxLayout;
class QLabel;
class QFrame;
class QResizeEvent;
class QTableView;
class KtdAutoCodeParam;

/**
 * @brief Ktd Panel Table
 */
class KtdAtcTablePanel : public KtwBasePanel {
    Q_OBJECT;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcTablePanel(QWidget* parent);
    virtual ~KtdAtcTablePanel(); // @nodoc

signals:
    /**
     * @brief data changed
     * @param
     * @return void
     */
    void dataTableChanged();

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

public:
    /**
     * @brief initial
     */
    virtual KtCode build() override;

    /**
     * @brief slot onSelectionChanged
     *
     *
     * @return KtCode
     */
    KtCode onSelectionChanged();

    /**
     * @brief Set Accept On Notify Of Selection Change
     * @param[in] isConnect is Connect or not
     */
    void SetAcceptOnNotifyOfSelectionChanged(bool isConnect = true);

    /**
     * @brief set Parameter
     * @param core core pointer
     */
    void setParameter(const KtdAutoCodeCore_spr& core);

    /** @brief Set Params to Dialog */
    virtual int UpdateDialog() override;

    /**
     * @brief update Table Source
     *
     * @return KtCode
     */
    KtCode updateImageSource();

    /** @brief Update Params From Dialog */
    virtual int UpdateInfos() override;

    /** @brief Update dialog Sensitivity */
    virtual void UpdateSensitivity() override;

public slots:
    /**
     * @brief slot onDataChanged
     *
     * @param
     * @return KtCode
     */
    KtCode onDataChanged();

    /**
     * @brief slot onDirection
     *
     * @param direction 0:up -1:down
     * @return KtCode
     */
    KtCode onDirection(int direction);

    /**
     * @brief slot onInsertItem
     *
     *
     * @return KtCode
     */
    KtCode onInsertItem();

public:
    KtdAutoCodeCore_spr core; // core

protected:
    QVBoxLayout*         _layout{nullptr};      // layout for window
    QLabel*              _labelTitle{nullptr};  // title for panel
    QFrame*              _centerFrame{nullptr}; // center widget
    int                  _selectedRow{-1};      // selected row
    QTableView*          _tableView{nullptr};   // table
    KtdAutoCodeParam_spr parameter;             // parameter
};

#endif
