/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCmd.cpp
 */
// Qt
#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>

// Kt
#include "KtLicense.h"
#include "KtdAutoCodeCmd.h"
#include "KtdAutoCodeUI.h"
#include "KtdAutoCodeView.h"
#include "KtwBasePanel.h"

// KtdAutoCode
#include "../KtdAutoCodeItf/public/KtdAutoCodeCore.h"
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"
#include "../KtdAutoCodeItf/public/KtinLoadDelegate.h"

// inside
#include "KtinInclude.h"

//------------------------------------------------
KtdAutoCodeCmd::KtdAutoCodeCmd(QObject* parent)
    : KtdBaseCmd(parent)
    , core(nullptr)
    , parameter(nullptr)
    , dialog(nullptr) {
    // Initial smart pointer
    parameter = std::make_shared<KtdAutoCodeParam>(); // initial smart
    core      = std::make_shared<KtdAutoCodeCore>();  // initial smart

    // 智能指针赋值
    core->parameter = parameter;
}
//------------------------------------------------
KtdAutoCodeCmd::~KtdAutoCodeCmd() {
    if (core) core->configOfAppSave(); // write config of app

    //  delete
    KTDelete(dialog);
    parameter = nullptr;
    core      = nullptr;

    // only set NULL
}
//------------------------------------------------
int KtdAutoCodeCmd::buildDialog(QWidget* parent) {
    qDebug() << "KtdAutoCodeCmd:buildDialog";
    if (NULL != dialog) return (_build = 100301);

    // dialog
    dialog            = new KtdAutoCodeView(parent);
    _build            = this->bind(dialog);
    dialog->parameter = parameter;
    dialog->core      = core;

    if (0 == _build) {
        _build = dialog->build();

        dialog->show();
    }

    // 检查 KAC 自动代码许可
    KtCode code = Kt::License::authorized(141258792, 160133544);
    if (code != 0) {
        // dialog->setEnabled(false); // 将QWidget设置为不可用 //TODO:临时屏蔽
        QMessageBox::critical(dialog, "License Error",
                              Kt::License::message(code).str()); // 弹出错误信息
    }

    // pass action
    connect(dialog, SIGNAL(sendAction(QString, QString)), this, SLOT(onAction(QString, QString)),
            Qt::QueuedConnection);

    connect(dialog, SIGNAL(loadModelFile(QString)), this, SLOT(onLoadModelFile(QString)),
            Qt::QueuedConnection);

    connect(this, SIGNAL(sendUpdateFooter(QString)), dialog, SLOT(onFooterMessage(QString)),
            Qt::QueuedConnection);

    connect(this, SIGNAL(errorDetected(QString)), dialog, SLOT(onErrorDetected(QString)),
            Qt::QueuedConnection);

    // connect signal/slot for async load
    connect(KtinLoadDelegate::getInstance().get(), SIGNAL(done()), this, SLOT(onUpdateModel()),
            Qt::QueuedConnection);

    connect(this, SIGNAL(sendDirection(int)), dialog, SIGNAL(sendDirection(int)));

    connect(this, SIGNAL(sendInsertItem()), dialog, SIGNAL(sendInsertItem()));

    connect(this, SIGNAL(sendOutputCopy()), dialog, SIGNAL(sendOutputCopy()));

    connect(this, SIGNAL(sendOutputPaste()), dialog, SIGNAL(sendOutputPaste()));

    connect(this, SIGNAL(sendOutputClear()), dialog, SIGNAL(sendOutputClear()));

    connect(this, SIGNAL(sendOutputStr(QString)), dialog, SIGNAL(sendOutputStr(QString)));

    connect(this, SIGNAL(searchReplace()), dialog, SIGNAL(searchReplace()));

    connect(this, SIGNAL(dataTableChanged()), dialog, SIGNAL(dataTableChanged()));

    // TODO 临时调试加载
    parameter->setDebugData(); // 设置临时数据

    onLoadConfig(); // 界面OK， load config

    onOpenCurrentFolder(); // 打开文件夹加载临时数据

    return _build;
}
//------------------------------------------------
QString KtdAutoCodeCmd::getIID() const {
    return IID_CMD_KtdAutoCodeCmd;
}
//------------------------------------------------
KtCode KtdAutoCodeCmd::judgeIfSave() {
    if (parameter->flagTableChanged == 1) {
        // 创建QMessageBox对象
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(dialog, "Confirm", "Do you want to save file changes?",
                                      QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Yes) {
            // 点击"Yes"：先保存文件
            qDebug() << "Yes";
            onSave();
        }
        else if (reply == QMessageBox::No) {
            // 点击"No"：继续操作
            qDebug() << "No";
        }
        else {
            // 点击"Cancel"、关闭对话框：退出
            qDebug() << "Cancel";
            return 1;
        }
    }
    return 0;
}
//------------------------------------------------
int KtdAutoCodeCmd::onAction(const QString& iid, const QString& value) {
    if (nullptr == dialog) return 123456;

    if (0 == iid.compare("cn.kt.doc.AutoCode.View.Open")) {
        return onOpen();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Save")) {
        return onSave();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Search")) {
        emit searchReplace();
        return onSearch();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Refresh")) {
        return dialog->UpdateDialog();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Replace")) {
        emit searchReplace();
        return onReplace();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Toggle.Primary")) {
        onShowPrimarySideBar();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Project")) {
        if (dialog) dialog->toggleActionExtendPanel("cn.kt.doc.AutoCode.Panel.Project");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Table")) {
        if (dialog) dialog->toggleTablePanel("cn.kt.doc.AutoCode.Panel.Table");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Search")) {
        if (dialog) dialog->toggleControlPanel("cn.kt.doc.AutoCode.Panel.Search");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Property")) {
        if (dialog) dialog->togglePropertyPanel("cn.kt.doc.AutoCode.Panel.Property"); // toggle
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Toggle.Output")) {
        if (dialog) dialog->toggleOutputPanel("cn.kt.doc.AutoCode.Panel.Output"); // toggle
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Panel.Output")) {
        if (dialog) dialog->toggleOutputPanel("cn.kt.doc.AutoCode.Panel.Output"); // toggle
    }
    else if (0 == iid.compare(KT_IID_ACTION_KtwBasePanel_close)) {
        if (dialog) dialog->closePrimarySideBar(); // close PrimarySideBar
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Project.Read")) {
        if (judgeIfSave() != 0) return 0;
        onOpenCurrentFile(); // read current File
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Project.List")) {
        if (judgeIfSave() != 0) return 0;
        onOpenCurrentFolder(); // read current List
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Search.Replace")) {
        onReplace(); // replace string
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Search.Search")) {
        onSearch(); // search string
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Clone")) {
        onClone(); // paste item
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Copy")) {
        onCopy(); // copy item
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Delete")) {
        onDelete(); // delete item
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Insert")) {
        onInsert(); // insert item
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Move.Down")) {
        onMoveTableItems(1); // move table items
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Move.Up")) {
        onMoveTableItems(0); // move table items
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Sort")) {
        onSort(); // sort the ID
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Output.Copy")) {
        onOutputCopy(); // copy output
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Output.Paste")) {
        onOutputPaste(); // Paste output
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Output.Clear")) {
        onOutputClear(); // Paste output
    }
    else {
        KT_DEBUG_FUNCTION_NAME_QT() << "Error: No Action for " << iid;
        return KT_E_INVALIDARG;
    }
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onClone() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;
    if (parameter->selectedRow < 0 || parameter->selectedRow >= parameter->spModelMain->rowCount())
        return 0;
    core->pasteItem(parameter->selectedRow);
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onCopy() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;
    if (parameter->selectedRow < 0 || parameter->selectedRow >= parameter->spModelMain->rowCount())
        return 0;
    core->copyItem(parameter->selectedRow);
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onDelete() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;
    core->deleteItem(parameter->selectedRow);
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onInsert() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!core) return KT_E_POINTER;
    emit sendInsertItem();
    return 0;
}
//------------------------------------------------
int KtdAutoCodeCmd::onLoadModelFile(const QString& filePath) {
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT() << filePath;
    KtinError error;

    // fetch data from network and/or file
    KtinLoadDelegate::getInstance()->fetchData(filePath, &error);

    if (error.error != KtinError::NoError) {
        emit errorDetected(error.errorString());
        qDebug() << "load json file error:" << error.errorString();
        return KT_E_FILE_OPEN;
    }
    return 0;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onMoveTableItems(int direction) {
    // direction 0:up -1:down
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();
    emit sendDirection(direction);

    return 0;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onOpenCurrentFolder() {
    if (parameter->CurrentFolder.size() < 5) return KT_E_INVALIDARG;
    if (!QDir(parameter->CurrentFolder).exists()) {
        QMessageBox::information(nullptr, "KtdAutoCode",
                                 "The folder does not exist:" + parameter->CurrentFolder);
        return KT_E_FILE_EXISTS;
    }

    int code = core->checkoutFileList();
    if (code) {
        qDebug() << "onOpenCurrentFolder() error: " << code;
        return code;
    }

    // 默认加载第一个
    if (parameter->fileList.size()) {
        parameter->CurrentFile = parameter->fileList[ 0 ]; //  文件

        return onOpenCurrentFile(); // 加载文件
    }

    return code;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onOpenCurrentFile() {
    if (parameter->CurrentFile.size() < 5) return KT_E_INVALIDARG;

    // 加载文件
    qDebug() << "parameter->CurrentFile =" << parameter->CurrentFile;
    // 加载文件
    QDir    dir(parameter->CurrentFolder);
    QString filePath = dir.filePath(parameter->CurrentFile);
    qDebug() << "filePath =" << filePath;

    int code = onLoadModelFile(filePath);

    dialog->UpdateDialog();
    return code;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onLoadConfig() {
    if (!core) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();

    core->configOfAppRead(); // 读取APP 用户配置
    parameter->dump(false);  // 不打印列表
    dialog->UpdateDialog();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOpen() {
    KT_DEBUG_FUNCTION_NAME_QT();

    // user current folder
    QString folderPath = parameter->CurrentFolder;
    int     code       = 0;

    //    check path
    if (!folderPath.isEmpty()) {
        // folderPath = QDir::homePath();
        folderPath = "E:\\workspace\\Kt\\KtCore";
        qDebug() << "folderPath is Empty, set default " << folderPath;
    }

    // get user select file path
    folderPath = QFileDialog::getExistingDirectory(dialog, tr("Open Folder"), folderPath,
                                                   QFileDialog::ShowDirsOnly |
                                                       QFileDialog::DontResolveSymlinks);
    // check
    if (folderPath.size()) {
        parameter->CurrentFolder = folderPath;
        qDebug() << "CurrentFolder set to" << parameter->CurrentFolder;
    }
    else {
        return KT_E_INVALIDARG;
    }
    return onOpenCurrentFolder();
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOutputClear() {
    KT_DEBUG_FUNCTION_NAME_QT();
    emit sendOutputClear();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOutputCopy() {
    KT_DEBUG_FUNCTION_NAME_QT();
    emit sendOutputCopy();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOutputPaste() {
    KT_DEBUG_FUNCTION_NAME_QT();
    emit sendOutputPaste();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onReplace() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!core) return KT_E_POINTER;

    return core->calculate(); // 仅供测试CLI调用VB
    // 直接调用原有接口or自己写函数？
    //  return core->replace(parameter->CurrentFolder, parameter->SearchStr, parameter->ReplaceStr);
    //   TODO:更新output输出框
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onSave() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!core) return KT_E_POINTER;

    // core->calculate(); // 仅供测试CLI调用VB
    parameter->flagTableChanged = 0;

    QString filePath = parameter->CurrentFolder + "/" + parameter->CurrentFile;
    return core->configOfClassSave(filePath);
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onSearch() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!core) return KT_E_POINTER;

    // return core->calculate(); // 仅供测试CLI调用VB
    //  直接调用原有接口or自己写函数？
    parameter->folderCount        = 0;
    parameter->fileCount          = 0;
    parameter->textCount          = 0;
    parameter->textCounts         = 0;
    parameter->stringOutput       = "=>Searching! Please wait!\n";
    parameter->stringOutputFolder = "";
    parameter->stringOutputFile   = "";
    parameter->stringOutputText   = "";

    if (parameter->ControlReplace == 0) {
        emit sendOutputStr("Please select the search type!");
        return 0;
    }
    core->searchStr(parameter->CurrentFolder, parameter->SearchStr);

    if ((parameter->ControlReplace & (1 << 0)) == (1 << 0)) {
        parameter->stringOutputFolder =
            " == Step:search folder\n" + parameter->stringOutputFolder +
            ":..Find. Folder ==> count = " + QString::number(parameter->folderCount) + "\n\n";
    }

    if ((parameter->ControlReplace & (1 << 1)) == (1 << 1)) {
        parameter->stringOutputFile =
            " == Step:search file\n" + parameter->stringOutputFile +
            ":..Find. File ==> count = " + QString::number(parameter->fileCount) + "\n\n";
    }

    if ((parameter->ControlReplace & (1 << 2)) == (1 << 2)) {
        parameter->stringOutputText =
            " == Step:search text\n" + parameter->stringOutputText +
            ":..Find. Text ==> count = " + QString::number(parameter->textCounts) + "\n\n";
    }

    parameter->stringOutput = parameter->stringOutput + parameter->stringOutputFolder +
                              parameter->stringOutputFile + parameter->stringOutputText +
                              "------------SUCCEED-----------\n";

    emit sendOutputStr(parameter->stringOutput);
    // qDebug() << parameter->stringOutput;

    return 0;

    //   TODO:更新output输出框
}
//--------------------------------------------------
void KtdAutoCodeCmd::onShowPrimarySideBar() {
    dialog->togglePrimarySideBar();
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onSort() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!core) return KT_E_POINTER;

    KtCode err = core->sort();
    emit   dataTableChanged();
    return err;
}
//------------------------------------------------
void KtdAutoCodeCmd::onUpdateModel() {
    KT_DEBUG_FUNCTION_NAME_QT();
    // load data in model
    if (parameter) {
        parameter->dump();
        parameter->spModelMain->loadData();                       // model
        KtinLoadDelegate::getInstance()->loadFromSwap(parameter); // 转移数据,非model
    }
    if (dialog) dialog->UpdateDialog(); // 界面更新、自动缩放
}
