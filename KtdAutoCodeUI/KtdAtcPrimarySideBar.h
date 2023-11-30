/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcPrimarySideBar.h
 * @version		V1.0
 * @brief		Ktd Panel Action Extend
 */
#ifndef KtdAtcPrimarySideBar_H
#define KtdAtcPrimarySideBar_H

// Qt
#include <QBoxLayout>
#include <QFrame>

// Ktw
#include "KtCode.h"

// Ktd
#include "KtdAutoCodeDefine.h"

class QVBoxLayout;
class KtdAtcActionExtendPanel;
class KtdAtcControlPanel;
class KtdAtcPropertyPanel;

/**
 * @brief Ktd Panel Action Extend
 */
class KtdAtcPrimarySideBar : public QFrame {
    Q_OBJECT;

signals:
    /**
     * @brief emit change signal
     * @param
     * @return
     */
    void panelPropertyChanged();

    /**
     * @brief emit action signal
     * @param iid action iid
     * @param value extend value
     * @return int
     */
    int sendAction(const QString& iid, const QString& value = "");

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtdAtcPrimarySideBar(QWidget* parent);
    virtual ~KtdAtcPrimarySideBar(); // @nodoc

public:
    /**
     * @brief initial
     */
    virtual KtCode build(KtdAtcPropertyParam_spr& smart);

    /**
     * @brief count Visible Frames
     */
    KtCode KtdAtcPrimarySideBar::countVisibleFrames();

    /**
     * @brief check
     */
    bool isPanelActionExtendIsVisible() const;

    /**
     * @brief check
     */
    bool isPanelActionExtendNull() const;

    /**
     * @brief check
     */
    bool isPanelImageControlIsVisible() const;

    /**
     * @brief check
     */
    bool isPanelImageControlNull() const;

    /**
     * @brief check
     */
    bool isPanelPropertyIsVisible() const;

    /**
     * @brief check
     */
    bool isPanelPropertyNull() const;

    /**
     * @brief show
     */
    KtCode KtdAtcPrimarySideBar::showPanelActionExtend();

    /**
     * @brief show
     */
    KtCode KtdAtcPrimarySideBar::showPanelImageControl();

    /**
     * @brief show
     */
    KtCode KtdAtcPrimarySideBar::showPanelProperty();

    /**
     * @brief update Table Panel
     *
     * @return KtCode
     */
    KtCode KtdAtcPrimarySideBar::updatePropertyPanel();

public slots:
    /**
     * @brief on Panel Img Property Changed
     */
    void onPanelPropertyChanged();

private:
    /**
     * @brief init tool expand bar Layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    void initActionExtendLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init image parse area layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    void initImageControlLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init property Layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    void initPropertyLayout(QWidget* parent, QBoxLayout* layout, KtdAtcPropertyParam_spr& smart);

protected:
    QVBoxLayout*             _mainExpandVLayout; // layout for primary side bar
    KtdAtcActionExtendPanel* _panelActionExtend; // Panel tool check
    KtdAtcControlPanel*      _panelTableControl; // Panel image check
    KtdAtcPropertyPanel*     _panelProperty;     // Img Property
};

#endif
