/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtwOutputPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Output
 */
#ifndef KtwOutputPanel_H
#define KtwOutputPanel_H

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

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
     * @brief initial
     */
    virtual KtCode build() override;

    /**
     * @brief get text box
     */
    QString getTextBox();

    /**
     * @brief set text box
     */
    void setTextBox(QString text);

protected:
    QLabel*      _labelTitle; // title for panel
    QVBoxLayout* _layout;     // layout for window
    QString      _title1;     // panel title string
    QTextEdit*   _textBox;    // text for output
};

#endif
