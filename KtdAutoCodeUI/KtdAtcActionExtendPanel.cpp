/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtdAtcActionExtendPanel.cpp
 */

// Qt
#include <QVBoxLayout>
#include <QListView>
#include <QStandardItem>

// Kt
#include "KtdAtcActionExtendPanel.h"
#include "KtwActionToolbar.h"
#include "ui_KtdAtcConfigFilesFrame.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtdAtcActionExtendPanel::KtdAtcActionExtendPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    // , _mainLayout(nullptr)
    , ui(new Ui::KtdAtcConfigFilesFrame)
    , parameter(nullptr){
}
//--------------------------------------------------------
KtdAtcActionExtendPanel::~KtdAtcActionExtendPanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;

    // not use
    parameter = nullptr; // not use

    // release
    KTDelete(ui);
}
//--------------------------------------------------------
KtCode KtdAtcActionExtendPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("Config Files"));
    KtwBasePanel::setMinimumHeight(TOOL_EXPAND_HEIGHT);
    KtwBasePanel::setBaseSize(TOOL_EXPAND_WIDTH, TOOL_EXPAND_HEIGHT);
    KtwBasePanel::setIcon("ktd-receiver-toolbar-tool.svg"); // icon
    KtCode code = KtwBasePanel::build();                    // build

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    ui->fileListView->setVisible(false);
    ui->fileListView->setContentsMargins(10,10,10,10);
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
void KtdAtcActionExtendPanel::initialComboCurtFolder() {
    // TODO delete
}
//----------------------------------------
void KtdAtcActionExtendPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    this->UpdateInfos();              // get values
    this->UpdateDialog();             // refresh dialog
    emit valueChanged();              // send signal

    qDebug() << parameter->json(); // for debug values
}
//----------------------------------------
void KtdAtcActionExtendPanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcActionExtendPanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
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
void KtdAtcActionExtendPanel::setParameter(KtdAutoCodeParam_spr& smart) {
    parameter = smart;
}
//----------------------------------------
int KtdAtcActionExtendPanel::UpdateDialog() {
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

    //update recent folder
    ui->comboBoxRecentFolders->clear();
    for (QString item:parameter->RecentFolders)
    {
       ui->comboBoxRecentFolders->addItem(item);
    }

    const QStringList&  fileList = parameter->fileList;
    if (fileList.isEmpty()) return 0;

    //创建一个QStandardItemModel实例 
    QStandardItemModel model(0, 1);//row,column, 
    ui->fileListView->setModel(&model);
    ui->fileListView->setWindowTitle("File List");
    //prepare model
    for (const QString filePath:fileList)
    {
        QString fileName = filePath.right(filePath.length() - filePath.lastIndexOf("/") - 1); 
        model.appendRow(new QStandardItem(fileName));
    }
    ui->fileListView->show();//刷新列表parameter


    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcActionExtendPanel::UpdateInfos() {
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
void KtdAtcActionExtendPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
     ui->fileListView->setVisible(parameter->fileList.size() > 0?true:false);
}

