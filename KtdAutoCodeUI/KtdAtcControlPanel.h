/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcControlPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Control
 */
#ifndef KtdAtcControlPanel_H
#define KtdAtcControlPanel_H

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

class QVBoxLayout;
class QLabel;

/**
 * @brief Ktd Panel Control for Auto Code
 */
class KtdAtcControlPanel : public KtwBasePanel {
    Q_OBJECT;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcControlPanel(QWidget* parent);
    virtual ~KtdAtcControlPanel(); // @nodoc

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
