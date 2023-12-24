/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcCodePropertyPanel.h
 * @version		V1.0
 * @brief		Ktd Panel Property
 */
#ifndef KtdAtcCodePropertyPanel_H
#define KtdAtcCodePropertyPanel_H

// Ktw
#include "KtCode.h"
#include "KtwBasePanel.h"

// Ktd
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeParam.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class KtdAtcCodePropertyFrame;
}
QT_END_NAMESPACE

class QVBoxLayout;
class QLabel;

/**
 * @brief Ktd Panel Property
 */
class KtdAtcCodePropertyPanel : public KtwBasePanel {
    Q_OBJECT;
    friend class KtdAutoCodeView;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcCodePropertyPanel(QWidget* parent);
    virtual ~KtdAtcCodePropertyPanel(); // @nodoc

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
    void onValueChanged();

private:
    KtdAutoCodeParam_spr     parameter;   // Param
    Ui::KtdAtcCodePropertyFrame* ui;          // inside ui
    QString                  _title1;     // panel title string
    QVBoxLayout*             _layout;     // layout for window
    QLabel*                  _labelTitle; // title for panel
};

#endif
