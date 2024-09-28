/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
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

    // // 1, CurrentFolder, ,NO ACTION, QLineEdit,0

    // // 2, CurrentFile, ,NO ACTION, ,0

    // // 3, NamePrefix,
    // ui->lineEditNamePrefix->setText( parameter->NamePrefix);

    // // 4, NameMiddle,
    // ui->lineEditNameMiddle->setText( parameter->NameMiddle);

    // // 5, NameSpace,
    // ui->lineEditNameSpace->setText( parameter->NameSpace);

    // // 6, AppendFunction,
    // ui->comboBoxAppendFunction->setEditText(parameter->AppendFunction);

    // // 7, suffixList, ,NO ACTION, ,0

    // // 8, SearchStr,
    // ui->lineEditSearchStr->setText( parameter->SearchStr);

    // // 9, ReplaceStr,
    // ui->lineEditReplaceStr->setText( parameter->ReplaceStr);

    // // 10, IsSingleSuffix, ,NO ACTION, QCheckBox,0

    // // 11, ControlReplace,
    // ui->checkBoxControlReplace0->setChecked( parameter->ControlReplace & (1<<0));
    // ui->checkBoxControlReplace1->setChecked( parameter->ControlReplace & (1<<1));
    // ui->checkBoxControlReplace2->setChecked( parameter->ControlReplace & (1<<2));
    // ui->checkBoxControlReplace3->setChecked( parameter->ControlReplace & (1<<3));

    // // 12, spModelMain, ,NO ACTION, ,0

    // // 13, selectedRow, ,NO ACTION, ,0

    // // 14, tempItem, ,NO ACTION, ,0

    // // 15, folderCount, ,NO ACTION, ,0

    // // 16, fileCount, ,NO ACTION, ,0

    // // 17, textCount, ,NO ACTION, ,0

    // // 18, textCounts, ,NO ACTION, ,0

    // // 19, stringOutput, ,NO ACTION, ,0

    // // 20, stringOutputFolder, ,NO ACTION, ,0

    // // 21, stringOutputFile, ,NO ACTION, ,0

    // // 22, stringOutputText, ,NO ACTION, ,0

    // // 23, flagTableChanged, ,NO ACTION, ,0

    // // 24, ControlOutput,
    // ui->checkBoxControlOutput0->setChecked( parameter->ControlOutput & (1<<0));
    // ui->checkBoxControlOutput1->setChecked( parameter->ControlOutput & (1<<1));

    // // 25, outputList, ,NO ACTION, ,0

    // // 100, RecentFolders, ,NO ACTION, QComboBox,0

    // // 101, fileList, ,NO ACTION, ,0

    // // clang-format on
    // // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE DIALOG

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

    QStringList fileList = parameter->fileList;
    if (fileList.isEmpty()) {
        qDebug() << "fileList is empty";
        return 0;
    }

    _fileModel.clear();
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

    // ===========================================
    // Kt Auto Code: Param Update QT param
    // ===========================================

    // START KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

    // clang-format off

    // 1, CurrentFolder, ,NO ACTION, QLineEdit,0

    // 2, CurrentFile, ,NO ACTION, ,0

    // 3, NamePrefix, 
    // parameter->NamePrefix = ui->lineEditNamePrefix->text();

    // 4, NameMiddle, 
    // parameter->NameMiddle = ui->lineEditNameMiddle->text();

    // 5, NameSpace, 
    // parameter->NameSpace = ui->lineEditNameSpace->text();

    // 6, AppendFunction, 
    // parameter->AppendFunction = ui->comboBoxAppendFunction->currentText();

    // 7, suffixList, ,NO ACTION, ,0

    // 8, SearchStr, 
    // parameter->SearchStr = ui->lineEditSearchStr->text();

    // 9, ReplaceStr, 
    // parameter->ReplaceStr = ui->lineEditReplaceStr->text();

    // 10, IsSingleSuffix, ,NO ACTION, QCheckBox,0

    // 11, ControlReplace, 
    // parameter->ControlReplace=0;
    // if (ui->checkBoxControlReplace0->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<0); }
    // if (ui->checkBoxControlReplace1->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<1); }
    // if (ui->checkBoxControlReplace2->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<2); }
    // if (ui->checkBoxControlReplace3->isChecked()) { parameter->ControlReplace = parameter->ControlReplace | (1<<3); }


    // 12, spModelMain, ,NO ACTION, ,0

    // 13, selectedRow, ,NO ACTION, ,0

    // 14, tempItem, ,NO ACTION, ,0

    // 15, folderCount, ,NO ACTION, ,0

    // 16, fileCount, ,NO ACTION, ,0

    // 17, textCount, ,NO ACTION, ,0

    // 18, textCounts, ,NO ACTION, ,0

    // 19, stringOutput, ,NO ACTION, ,0

    // 20, stringOutputFolder, ,NO ACTION, ,0

    // 21, stringOutputFile, ,NO ACTION, ,0

    // 22, stringOutputText, ,NO ACTION, ,0

    // 23, flagTableChanged, ,NO ACTION, ,0

    // 24, ControlOutput, 
    // parameter->ControlOutput=0;
    // if (ui->checkBoxControlOutput0->isChecked()) { parameter->ControlOutput = parameter->ControlOutput | (1<<0); }
    // if (ui->checkBoxControlOutput1->isChecked()) { parameter->ControlOutput = parameter->ControlOutput | (1<<1); }

    // 25, outputList, ,NO ACTION, ,0

    // 100, RecentFolders, ,NO ACTION, QComboBox,0

    // 101, fileList, ,NO ACTION, ,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeParam QT UPDATE INFORS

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
