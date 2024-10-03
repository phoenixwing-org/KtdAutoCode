/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeView.h
 * @brief       Auto Code View class
 */

#ifndef KtdAutoCodeView_H
#define KtdAutoCodeView_H

// Qt
#include <QBoxLayout>
#include <QFileDialog>
#include <QLabel>
#include <QPaintEvent>
#include <QVariant>
#include <QWidget>

// Kt
#include "KtdBaseView.h"

// Ktd
#include "KtdAtcConfigFilesPanel.h"
#include "KtdAutoCodeDefine.h"
#include "KtdAutoCodeUI.h"

class QWidget;
class QResizeEvent;
class KtwActivityBar;
class KtdAutoCodeParam;
class KtwOutputPanel;
class KtdAtcFindReplacePanel;
class KtdAtcTablePanel;
class KtdAtcConfigFilesPanel;
class KtdAtcCodePropertyPanel;
class KtdAtcPrimarySideBar;

/**
 * @brief Class KtdAutoCodeView
 */
class ExportedByKtdAutoCodeUI KtdAutoCodeView : public KtdBaseView {
    Q_OBJECT;
    // Q_DISABLE_COPY(KtdAutoCodeView);

public: // base Construct
    explicit KtdAutoCodeView(QWidget* parent = nullptr);
    virtual ~KtdAutoCodeView() override;

signals:
    /**
     * @brief want show document
     *
     * @param content tab index
     * @return
     */
    void contentChange(QVariant text);

    /**
     * @brief data changed
     * @param
     * @return void
     */
    void dataTableChanged();

    /**
     * @brief
     *
     */
    void loadModelFile(QString path);

    /**
     * @brief send searchReplace
     * @param
     * @return void
     */
    void searchReplace();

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

    /**
     * @brief send output clear
     *
     * @return void
     */
    void sendOutputClear();

    /**
     * @brief send output copy
     *
     * @return void
     */
    void sendOutputCopy();

    /**
     * @brief send output paste
     *
     * @return void
     */
    void sendOutputPaste();

    /**
     * @brief send output string
     *
     * @return void
     */
    void sendOutputStr(const QString& outputStr);

    /**
     * @brief signal for primarySideBar hide
     *
     */
    void sendPrimarySideBarHide(bool state, QString iid);

public:
    /**
     * @brief Build Dialog
     *
     * @return int error code
     */
    int build() override;

    /**
     * @brief close PrimarySideBar
     */
    void closePrimarySideBar();

    /**
     * @brief get IID
     *
     * @return QString IID String
     */
    QString getIID() const override;

    /**
     * @brief Show a MessageBox of error
     * @param errStr error information
     * @return void
     */
    void showErrorDialog(const QString& errStr);

    /**
     * @brief update tool expand
     *
     */
    void toggleActionExtendPanel(QString iid);

    /**
     * @brief toggle Code Control Panel
     *
     */
    void toggleControlPanel(QString iid);

    /**
     * @brief toggle Table Panel
     *
     */
    void toggleTablePanel(QString iid);

    /**
     * @brief toggle Panel Output
     */
    void toggleOutputPanel(QString iid);

    /**
     * @brief update MainExpand(
     *
     */
    void togglePrimarySideBar();

    /**
     * @brief toggle Panel Property
     *
     */
    void togglePropertyPanel(QString iid);

    /** @brief Set Params to Dialog */
    virtual int UpdateDialog() override;

    /**
     * @brief update Table Panel
     *
     * @return KtCode
     */
    KtCode updateTablePanel();

    /**
     * @brief update Config File Panel
     *
     * @return KtCode
     */
    KtCode updateConfigFilePanel();

    /** @brief Update Params From Dialog */
    virtual int UpdateInfos() override;

    /** @brief Update dialog Sensitivity */
    virtual void UpdateSensitivity() override;

public slots:

    /**
     * @brief Slot callback for visualize error
     * @param error string
     * @return void
     */
    void onErrorDetected(const QString& errStr);

    /**
     * @brief Slot callback for update footer
     * @param footerStr string
     * @return void
     */
    void onFooterMessage(const QString& footerStr);

    /**
     * @brief on output clear
     */
    void onOutputClear();

    /**
     * @brief on output string
     */
    void onOutputStr(const QString& outputStr);

    /**
     * @brief on output copy
     */
    void onOutputCopy();

    /**
     * @brief on output copy
     */
    void onOutputPaste();

    /**
     * @brief on Panel Panel Property Changed
     */
    void onPanelPropertyChanged();

private:
    /**
     * @brief init tool active layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    void initActivityBarLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init image parse area layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    // void initControlLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init Panel panel Layout
     * @param parent parent widget
     * @param layout layout for add widget
     */
    void initTableLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init message
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    void initOutputLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init property Layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    // void initPropertyLayout(QWidget* parent, QBoxLayout* layout);

    /**
     * @brief init tool expand bar Layout
     * @param parent parent widget
     * @param layout layout for add widget
     *
     */
    // void initActionExtendLayout(QWidget* parent, QBoxLayout* layout);

public:
    KtdAutoCodeParam_spr parameter; // parameter
    KtdAutoCodeCore_spr  core;      // core inside
private:
    KtdHeader*               _header{nullptr};            // header widget
    QWidget*                 _center{nullptr};            // center widget
    KtdFooter*               _footer{nullptr};            // footer widget
    KtwActivityBar*          _activityBar{nullptr};       // activity bar
    KtdAtcPrimarySideBar*    _primarySideBar{nullptr};    // main expand frame
    KtwOutputPanel*          _panelOutput{nullptr};       // Panel law check
    KtdAtcTablePanel*        _panelTable{nullptr};        // Panel table
    KtdAtcCodePropertyPanel* _panelCodeProperty{nullptr}; // Panel Property
    KtdAtcFindReplacePanel*  _panelFindReplace{nullptr};  // Panel Control
    KtdAtcConfigFilesPanel*  _panelConfigFiles{nullptr};
    // Panel tool check
};
#endif
