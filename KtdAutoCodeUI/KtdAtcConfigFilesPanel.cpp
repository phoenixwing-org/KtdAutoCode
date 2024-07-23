/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcConfigFilesPanel.cpp
 */

// Qt
#include <QListView>
#include <QStandardItem>
#include <QVBoxLayout>

// Kt
#include "KtdAtcConfigFilesPanel.h"
#include "KtwActionToolbar.h"
#include "ui_KtdAtcConfigFilesFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcConfigFilesPanel::KtdAtcConfigFilesPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    // , _mainLayout(nullptr)
    , ui(new Ui::KtdAtcConfigFilesFrame)
    , parameter(nullptr) {
}
//--------------------------------------------------------
KtdAtcConfigFilesPanel::~KtdAtcConfigFilesPanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcConfigFilesPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("PROJECT"));
    KtwBasePanel::setMinimumHeight(TOOL_EXPAND_HEIGHT);
    KtwBasePanel::setBaseSize(TOOL_EXPAND_WIDTH, TOOL_EXPAND_HEIGHT);
    // KtwBasePanel::setIcon("cn.kt.doc.AutoCode.Panel.Project.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    // toolbar
    {
        KtwActionToolbar* toolbar = new KtwActionToolbar(this);
        toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
        toolbar->_iconSize        = QSize(20, 20);

        // build toolbar by iid
        code = toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Project, KtwActionToolbar::HorizontalIcon);
        KtwBasePanel::addTitleWidget(new QFrame(this), 1);
        KtwBasePanel::addTitleWidget(toolbar, 0);

        // pass action signal
        connect(toolbar, &KtwActionToolbar::sendAction,
                [ = ](const QString& iid, const QString& value) {
                    // debug
                    qDebug() << iid << "," << value;
                    emit sendAction(iid, value);
                });
    }

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    ui->listViewConfigFiles->setVisible(true);
    ui->listViewConfigFiles->setContentsMargins(10, 10, 10, 10);
    UpdateDialog(); // Update dialog

    // // 主框架 代码创建
    // QFrame* center = new QFrame(this);
    // KtwBasePanel::addWidget(center, 1); // add to layout
    // center->setMinimumHeight(90);       // TOOL_EXPAND_HEIGHT
    // center->setStyleSheet("background-color:#00BAAD;border:none");

    // _mainLayout = new QVerticalLayout(center);
    // mainLayout->setSpacing(0);
    // mainLayout->setContentsMargins(0, 0, 0, 0);

    // //folderLayout
    // QHBoxLayout* folderLayout = new QHBoxLayout(mainLayout);
    // folderLayout->setSpacing(0);
    // folderLayout->setContentsMargins(0, 0, 0, 0);
    // folderLayout->setAlignment(Qt::AlignLeft);
    // folderLayout->setContentsMargins(0, 0, 0, 0);

    // // 文件夹选择
    // QLabel* folderLabel = new QLabel(folderLayout);
    // folderLabel->setStyleSheet("border:none;background-color:#00BAAD;");
    // folderLabel->setText("folder");
    // folderLabel->setMinimumHeight(30);
    // folderLabel->setAlignment(Qt::AlignCenter);
    // folderLayout->addWidget(folderLabel);

    // QLineEdit folderEdit = new QLineEdit(folderLayout);
    // folEdit->setPlaceholderText("请输入文件夹路径");
    // folderEdit->setStyleSheet("border:none;background-color:#00BAAD;");
    // folderEdit->setMinimumHeight(30);
    // folderEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // folderEdit->setAlignment(Qt::AlignCenter);
    // folderLayout->addWidget(folderEdit);
    // folderLayout->setSpacing(0);
    // folderLayout->setContentsMargins(0, 0, 0, 0);

    return 0;
}
//----------------------------------------
void KtdAtcConfigFilesPanel::initialComboCurtFolder() {
    // TODO delete
}
//----------------------------------------
void KtdAtcConfigFilesPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcConfigFilesPanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcConfigFilesPanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
    KT_DEBUG_FUNCTION_NAME_QT();

    if (isConnect) {
        connect(ui->comboBoxRecentFolders, SIGNAL(currentIndexChanged(int)), this,
                SLOT(onValueChanged()), Qt::UniqueConnection); // connect unique
    }
    else {
        disconnect(ui->comboBoxRecentFolders, 0, 0, 0); // disconnect all
    }
}
//----------------------------------------
void KtdAtcConfigFilesPanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtdAtcConfigFilesPanel::UpdateDialog() {
    if (nullptr == parameter) return 0;
    KT_DEBUG_FUNCTION_NAME_QT();

    // //===========================================
    // // Kt Auto Code: Param Update QT Dialog
    // //===========================================

    // // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

    // // clang-format off

    // // clang-format on
    // // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

    //=User code here:==========================================
    // update  param  to ui

    // update recent folder
    ui->comboBoxRecentFolders->clear();
    for (QString item : parameter->RecentFolders) {
        ui->comboBoxRecentFolders->addItem(item);
    }

    const QStringList& fileList = parameter->fileList;
    if (fileList.isEmpty()) return 0;

    // 创建一个QStandardItemModel实例
    QStandardItemModel model(0, 1); // row,column,
    ui->listViewConfigFiles->setModel(&model);
    ui->listViewConfigFiles->setWindowTitle("File List");
    // prepare model
    for (const QString filePath : fileList) {
        QString fileName = filePath.right(filePath.length() - filePath.lastIndexOf("/") - 1);
        model.appendRow(new QStandardItem(fileName));
    }
    ui->listViewConfigFiles->show(); // 刷新列表parameter

    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcConfigFilesPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    // ===========================================
    // Kt Auto Code: Param Update QT param
    // ===========================================

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

    // clang-format off

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

    // update ui to param
    // parameter->SearchStr = ui->lineEditSearchStr->text();

    return 0;
}
//----------------------------------------
void KtdAtcConfigFilesPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
    ui->listViewConfigFiles->setVisible(parameter->fileList.size() > 0 ? true : false);
}
