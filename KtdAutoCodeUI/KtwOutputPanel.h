/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtwOutputPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Output
 */
#ifndef KtwOutputPanel_H
#define KtwOutputPanel_H

// Qt
#include <QCheckBox>

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

// Ktd
#include "KtdAutoCodeParam.h"

class QVBoxLayout;
class QLabel;
class QTextEdit;

/**
 * @brief Ktd Panel Output
 */
class KtwOutputPanel : public KtwBasePanel {
    Q_OBJECT;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtwOutputPanel(QWidget* parent);
    virtual ~KtwOutputPanel(); // @nodoc

public:
    /**
     * @brief append message line
     */
    void messageAppendLine(const QString& text);

    /**
     * @brief clear message
     */
    void messageClear();

    /**
     * @brief initial
     */
    virtual KtCode build() override;

    /**
     * @brief copy to clipboard
     */
    void copyToClipboard();

    /**
     * @brief set set shared smart pointer
     * @param[in] smart shared smart pointer
     * @note
     */
    void setParameter(KtdAutoCodeParam_spr& smart);

    /** @brief Update Params From Dialog */
    virtual int UpdateInfos() override;

public slots:
    /** @brief Update parameter and send out value changed signal */
    void onValueChanged();

protected:
    KtdAutoCodeParam_spr parameter;           // Param
    QLabel*              _labelTitle;         // title for panel
    QVBoxLayout*         _layout;             // layout for window
    QString              _title1;             // panel title string
    QTextEdit*           _textBox;            // text for output
    QCheckBox*           _checkBoxAutoClear;  // auto clear
    QCheckBox*           _checkBoxPrintCodes; // print codes
};

#endif
