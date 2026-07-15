/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAtcConfigFilesPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Action Extend
 */
#ifndef KtdAtcConfigFilesPanel_H
#define KtdAtcConfigFilesPanel_H

// Qt
#include <QStandardItemModel>

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

// Ktd
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeParam.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class KtdAtcConfigFilesFrame;
}
QT_END_NAMESPACE

class QVBoxLayout;
class QLabel;

/**
 * @brief Ktd Panel Action Extend
 */
class KtdAtcConfigFilesPanel : public KtwBasePanel {
    Q_OBJECT;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcConfigFilesPanel(QWidget* parent);
    virtual ~KtdAtcConfigFilesPanel(); // @nodoc

signals:
    /**
     * @brief emit action signal
     * @param iid action iid
     * @param value extend value
     * @return int
     */
    int sendAction(const QString& iid, const QString& value = "");

    /**
     * @brief signal for value changed
     *
     */
    void valueChanged();

public:
    /**
     * @brief initial
     */
    virtual KtCode build() override;

    /**
     * @brief  initial Combo Color Count
     */
    void initialComboCurtFolder();

    /**
     * @brief  on Action
     */
    void onAction(const QString& iid, const QString& value);

    /**
     * @brief Set Accept On Notify Of Value Change
     * @param[in] isConnect is Connect or not
     */
    void SetAcceptOnNotifyOfValueChange(bool isConnect = true);

    /**
     * @brief set set shared smart pointer
     * @param[in] smart shared smart pointer
     * @note
     */
    void setParameter(KtdAutoCodeParam_spr& smart);

    /**
     * @brief
     *
     * @param msg
     */
    void showMessage(const QString& msg);

    /** @brief Set Params to Dialog */
    virtual int UpdateDialog() override;

    /** @brief Update Params From Dialog */
    virtual int UpdateInfos() override;

    /** @brief Update dialog Sensitivity */
    virtual void UpdateSensitivity() override;

public slots:

    /** @brief Update parameter and send out value changed signal */
    void onCurrentIndexChanged();

    /** @brief Update parameter and send out value changed signal */
    void onValueChanged();

private:
    KtdAutoCodeParam_spr        parameter;   // Param
    Ui::KtdAtcConfigFilesFrame* ui;          // inside ui
    QLabel*                     _labelTitle; // title for panel
    QVBoxLayout*                _layout;     // layout for window
    QString                     _title1;     // panel title string
    QStandardItemModel          _fileModel;  // model for tree view
};

#endif
