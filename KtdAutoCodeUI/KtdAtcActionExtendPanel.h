/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcActionExtendPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Action Extend
 */
#ifndef KtdAtcActionExtendPanel_H
#define KtdAtcActionExtendPanel_H

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

class QVBoxLayout;
class QLabel;

/**
 * @brief Ktd Panel Action Extend
 */
class KtdAtcActionExtendPanel : public KtwBasePanel {
    Q_OBJECT;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcActionExtendPanel(QWidget* parent);
    virtual ~KtdAtcActionExtendPanel(); // @nodoc

public:
    /**
     * @brief initial
     */
    virtual KtCode build() override;

protected:
    QLabel*      _labelTitle; // title for panel
    QVBoxLayout* _layout;     // layout for window
    QString      _title1;     // panel title string
};

#endif
