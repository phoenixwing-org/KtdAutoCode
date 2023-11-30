/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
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
class KtdAutoCodeParam;
class KtdAtcPropertyParam;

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

public:
    /**
     * @brief initial
     */
    virtual KtCode build() override;

    /**
     * @brief calculate panel's Widgets Size
     *
     */
    void calculateSize();

    /**
     * @brief resize panel's Widgets(draw)
     *
     */
    void resizeWidget();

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

protected:
    /** @brief resize Event */
    void resizeEvent(QResizeEvent* event) override;

public:
    KtdAutoCodeCore_spr core; // core

protected:
    QVBoxLayout*            _layout;      // layout for window
    QLabel*                 _labelTitle;  // title for panel
    QFrame*                 _centerFrame; // center widget
    KtdAtcPropertyParam_spr _propParam;   // parameter for properties
    KtdAutoCodeParam_spr    parameter;    // parameter
};

#endif
