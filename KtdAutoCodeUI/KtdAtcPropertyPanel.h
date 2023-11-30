/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcPropertyPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Property
 */
#ifndef KtdAtcPropertyPanel_H
#define KtdAtcPropertyPanel_H

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

// Ktd
#include "KtdAutoCodeDefine.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class KtdAtcPropertyFrame;
}
QT_END_NAMESPACE

class QVBoxLayout;
class QLabel;

/**
 * @brief Ktd Panel Property
 */
class KtdAtcPropertyPanel : public KtwBasePanel {
    Q_OBJECT;
    friend class KtdAutoCodeView;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcPropertyPanel(QWidget* parent);
    virtual ~KtdAtcPropertyPanel(); // @nodoc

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
     * @brief get shared smart pointer
     * @note outside pointer
     */
    KtdAtcPropertyParam_spr getParameter();

    /**
     * @brief  initial Combo Color Count
     */
    void initialComboImgColorCount();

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
    void setParameter(KtdAtcPropertyParam_spr& smart);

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
    void onValueChanged();

private:
    KtdAtcPropertyParam_spr  parameter;   // Property Param
    Ui::KtdAtcPropertyFrame* ui;          // inside ui
    QString                  _title1;     // panel title string
    QVBoxLayout*             _layout;     // layout for window
    QLabel*                  _labelTitle; // title for panel
};

#endif
