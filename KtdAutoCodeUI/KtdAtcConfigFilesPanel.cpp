/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtdAtcConfigFilesPanel.cpp
 */

// Qt
#include <QListView>
#include <QStandardItem>
#include <QStringList>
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
    , parameter(nullptr)
    , _fileModel(0, 1) // row,column,
{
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
                [ = ](const QString& iid, const QString& value) { onAction(iid, value); });
    }

    // add a center widget as the father of ui
    QWidget* center = new QWidget(this); // initial center
    KtwBasePanel::addWidget(center, 1);  // add to layout
    ui->setupUi(center);                 // initial ui

    // listViewConfigFiles
    ui->listViewConfigFiles->setModel(&_fileModel);
    ui->listViewConfigFiles->setVisible(true);
    ui->listViewConfigFiles->setContentsMargins(10, 10, 10, 10);

    ui->comboBoxRecentFolders->view()->setMinimumWidth(480); // 设置最小宽度

    // 无法连接，连接后会产生无限循环调用（comboBoxRecentFolders索引发生变更）
    //  SetAcceptOnNotifyOfValueChange(true);
    //  connect(ui->comboBoxRecentFolders, SIGNAL(currentIndexChanged(int)), this,
    //          SLOT(onCurrentIndexChanged()), Qt::UniqueConnection); // connect unique

    return 0;
}
//----------------------------------------
void KtdAtcConfigFilesPanel::initialComboCurtFolder() {
    // TODO delete
}
//----------------------------------------
void KtdAtcConfigFilesPanel::onAction(const QString& iid, const QString& value) {
    // debug     qDebug() << iid << "," << value;
    if (0 == iid.compare("cn.kt.doc.AutoCode.Project.List")) {
        // 获得当前的文件夹
        parameter->CurrentFolder = ui->comboBoxRecentFolders->currentText();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Project.Read")) {
        this->UpdateInfos(); // get values
    }

    emit sendAction(iid, value);
}
//----------------------------------------
void KtdAtcConfigFilesPanel::onCurrentIndexChanged() {
    // onAction("cn.kt.doc.AutoCode.Project.List", "");
    parameter->CurrentFolder = ui->comboBoxRecentFolders->currentText();
    emit sendAction("cn.kt.doc.AutoCode.Project.List", "");
}
//----------------------------------------
void KtdAtcConfigFilesPanel::onValueChanged() {
    if (nullptr == parameter) return; // check
    // SetAcceptOnNotifyOfValueChange(false); // disconnect
    this->UpdateInfos();  // get values
    this->UpdateDialog(); // refresh dialog
    emit valueChanged();  // send signal
    // onAction("cn.kt.doc.AutoCode.Project.List", ""); // 自动更新列表
    //  SetAcceptOnNotifyOfValueChange(true);            // reconnect
}
//----------------------------------------
void KtdAtcConfigFilesPanel::showMessage(const QString& msg) {
    qDebug() << msg;
}
//-----------------------------------------------
void KtdAtcConfigFilesPanel::SetAcceptOnNotifyOfValueChange(bool isConnect) {
    // KT_INSIDE_LOG();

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

    //=User code here:==========================================

    // update  param  to ui

    QStringList recentFoldersList;

    for (QString item : parameter->RecentFolders) {
        if (item.size() > 3) recentFoldersList.append(item);
    }

    ui->comboBoxRecentFolders->clear();
    for (const QString& folder : recentFoldersList) {
        ui->comboBoxRecentFolders->addItem(folder);
    }

    if (parameter->CurrentFolder.size() > 3) {
        ui->comboBoxRecentFolders->setCurrentText(parameter->CurrentFolder);
    }

    _fileModel.clear(); // 清空列表

    QStringList fileList = parameter->fileList;
    if (fileList.isEmpty()) {
        qDebug() << "fileList is empty";
        return 0;
    }

    // prepare model
    for (const QString filePath : fileList) {
        QString fileName = filePath.right(filePath.length() - filePath.lastIndexOf("/") - 1);
        _fileModel.appendRow(new QStandardItem(fileName));
    }

    ui->listViewConfigFiles->show(); // 刷新列表parameter

    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int KtdAtcConfigFilesPanel::UpdateInfos() {
    if (nullptr == parameter) return 0;

    // update ui to param

    // TODO get
    //  = ui->listViewConfigFiles->get();

    // 获取当前选中项的模型索引
    QModelIndex index = ui->listViewConfigFiles->currentIndex();

    // 如果有索引，获取它的内容
    if (index.isValid() && ui->listViewConfigFiles->model()) {
        QString itemText = ui->listViewConfigFiles->model()->data(index).toString();
        // 使用itemText

        qDebug() << "Selected item: " << itemText;
        if (itemText.size() > 3) parameter->CurrentFile = itemText;
    }
    qDebug() << "parameter->CurrentFile =" << parameter->CurrentFile;
    return 0;
}
//----------------------------------------
void KtdAtcConfigFilesPanel::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
    ui->listViewConfigFiles->setVisible(parameter->fileList.size() > 0 ? true : false);
}
