/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCmd.cpp
 */
// Qt
#include <QCoreApplication>
#include <QDebug>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QUrl>

// Kt
#include "KtTimer.h"
#include "KtdAutoCodeCmd.h"
#include "KtdAutoCodeUI.h"
#include "KtdAutoCodeView.h"
#include "KtinError.h"
#include "KtwBasePanel.h"

// KtdAutoCode
#include "../KtdAutoCodeItf/public/KtdAutoCodeCore.h"
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"
#include "../KtdAutoCodeItf/public/KtinLoadDelegate.h"

// inside
#include "KtinInclude.h"

KtdAutoCodeView* g_dialog = nullptr; // 公共变量

/**
 * @brief 自定义消息处理程序
 * @param[in] type message type
 * @param[in] context context
 * @param[in] msg message
 */
void myMessageOutput(QtMsgType type, const QMessageLogContext& context, const QString& msg) {
    if (g_dialog) {
        emit g_dialog->sendOutputStr(msg);
    }
}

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
    g_dialog  = nullptr;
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
    g_dialog          = dialog;
    _build            = this->bind(dialog);
    dialog->parameter = parameter;
    dialog->core      = core;

    if (0 == _build) {
        _build = dialog->build();

        dialog->show();
    }

    // 不检查 KAC 自动代码许可 使用到相关功能时会检查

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

    connect(this, SIGNAL(sendAction(QString, QString)), this, SLOT(onAction(QString, QString)),
            Qt::QueuedConnection);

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
KtCode KtdAutoCodeCmd::judgeIfConvert() {
    // 创建QMessageBox对象
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(dialog, "Confirm",
                                  "Do you want to convert CSV files to JSON files, overwrite the "
                                  "JSON file with the same name, and delete the CSV file?",
                                  QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    if (reply == QMessageBox::Yes) {
        // 点击"Yes"：继续操作
        qDebug() << "Yes";
    }
    else if (reply == QMessageBox::No) {
        // 点击"No"：关闭对话框：退出
        qDebug() << "No";
        return 1;
    }
    else {
        // 点击"Cancel"：关闭对话框：退出
        qDebug() << "Cancel";
        return 1;
    }

    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCmd::judgeIfSave(bool clearIfNotSave) {
    if (parameter->flagTableChanged != 0) {
        // 创建QMessageBox对象
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(dialog, "Confirm", "Do you want to save file changes?",
                                      QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Yes) {
            // 点击"Yes"：先保存文件
            // qDebug() << "Yes";
            onSave();
            if (parameter->flagTableChanged != 0) return 101228; // 保存失败
        }
        else if (reply == QMessageBox::No) {
            // 点击"No"：继续操作
            // qDebug() << "No";
            parameter->flagTableChanged = 0;
            if (clearIfNotSave) {
                parameter->OpenedFile   = "";
                parameter->OpenedFolder = "";
                // clear data
                KtinLoadDelegate::getInstance()->fetchData("", NULL);
            }
            return 0;
        }
        else {
            // 点击"Cancel"、关闭对话框：退出
            // qDebug() << "Cancel";
            return 101229; // 取消关闭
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
        return onReplace(false); // false:search
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Refresh")) {
        // 判断是否保存
        int code = judgeIfSave(false /* 不保存时不清空*/); // 取消或者没有保存成功，不执行下一步
        if (code == 0) code = dialog->UpdateDialog();
        // 输出信息
        QString msg = QString("Update Dialog, code=%2").arg(code);
        emit    sendOutputStr(msg);
        return code;
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Replace")) {
        emit searchReplace();
        return onReplace(true); // true:replace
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
        onOpenCurrentFile(); // read current File
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Project.List")) {
        onOpenCurrentFolder(); // read current List
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Project.ApplyAll")) {
        onApplyAll(); // apply all
        emit sendAction("cn.kt.doc.AutoCode.Project.List", "");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Project.ImportCsv")) {
        if (judgeIfConvert() != 0) return 0;
        onConvertFiles(); // convert Files
        emit sendAction("cn.kt.doc.AutoCode.Project.List", "");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Search.Replace")) {
        onReplace(true); // replace string
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Search.Search")) {
        onReplace(false); // search string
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
    else if (0 == iid.compare("cn.kt.doc.AutoCode.Table.Apply")) {
        onApply(); // on Apply
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.SettingDlg")) {
        onShowDialog(0); // 0:SettingDlg
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.FolderTool")) {
        onShowDialog(1); // 1:FolderTool
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.Help")) {
        onOpenWebsite(); // help
    }
    else {
        spdlog::error("Error: No Action for  [{0}].", iid.toLocal8Bit().constData());
        return KT_E_INVALIDARG;
    }
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onApply() {
    if (!core || !dialog) return KT_E_POINTER;

    dialog->UpdateInfos();
    core->pretreat();
    int code = core->update_auto_code(); // core's

    // message
    emit sendOutputStr(core->process_message_utf8());
    return code;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onApplyAll() {
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;

    // 判断是否保存
    int code = judgeIfSave(true /* 不保存就清空*/);
    if (code) return code; // 取消或者没有保存成功，不执行下一步

    QString OutputStr = "";
    // 读取json列表
    core->checkoutFileList();
    for (int i = 0; i < parameter->fileList.size(); i++) {
        // 挨个读取json文件
        QDir dir(parameter->CurrentFolder);
        parameter->CurrentFile = parameter->fileList.at(i);
        QString filePath       = dir.filePath(parameter->CurrentFile);
        int     code           = onLoadModelFile(filePath);
        onUpdateModel();

        // 应用文件
        onApply();
        // message
        if ((parameter->ControlOutput & (1 << 0)) == (1 << 0)) {
            OutputStr += QString::fromUtf8(core->process_message()) + "\n";
        }
    }
    // message
    if ((parameter->ControlOutput & (1 << 0)) == (1 << 0)) {
        emit sendOutputStr(OutputStr);
    }
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onClone() {
    // KT_INSIDE_LOG();
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;
    if (parameter->selectedRow < 0 || parameter->selectedRow >= parameter->spModelMain->rowCount())
        return 0;
    core->pasteItem(parameter->selectedRow);
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onConvertFiles() {
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;

    // 判断是否保存
    int code = judgeIfSave(true /* 不保存就清空*/);
    if (code) return code; // 取消或者没有保存成功，不执行下一步

    //  读取csv列表
    QStringList csvFileList = core->checkoutCSVFileList();
    for (int i = 0; i < csvFileList.size(); i++) {
        //   挨个读取csv文件
        QDir dir(parameter->CurrentFolder);
        parameter->CurrentFile = csvFileList.at(i);
        QString filePath       = dir.filePath(parameter->CurrentFile);
        int     code           = onLoadModelFile(filePath);
        onUpdateModel();

        //    转换成json文件并保存
        onSave();

        //    删除csv文件
        QFile file(filePath);
        QFile::remove(filePath);
    }

    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onCopy() {
    // KT_INSIDE_LOG();
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;
    if (parameter->selectedRow < 0 || parameter->selectedRow >= parameter->spModelMain->rowCount())
        return 0;
    core->copyItem(parameter->selectedRow);
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onDelete() {
    // KT_INSIDE_LOG();
    if (!parameter) return KT_E_POINTER;
    if (!core) return KT_E_POINTER;
    core->deleteItem(parameter->selectedRow);
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onInsert() {
    // KT_INSIDE_LOG();
    if (!core) return KT_E_POINTER;
    emit sendInsertItem();
    return 0;
}
//------------------------------------------------
int KtdAutoCodeCmd::onLoadModelFile(const QString& filePath) {
    if (!parameter) return KT_E_POINTER;
    // KT_DEBUG_FUNCTION_NAME_QT() << filePath;
    KtinError error;

    parameter->OpenedFile   = "";
    parameter->OpenedFolder = "";

    // fetch data from network and/or file
    KtinLoadDelegate::getInstance()->fetchData(filePath, &error);

    if (error.error != KtinError::NoError) {
        emit errorDetected(error.errorString());
        qDebug() << "load json file error:" << error.errorString();
        return KT_E_FILE_OPEN;
    }

    parameter->OpenedFile   = parameter->CurrentFile;
    parameter->OpenedFolder = parameter->CurrentFolder;

    return 0;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onMoveTableItems(int direction) {
    // direction 0:up -1:down
    if (!parameter) return KT_E_POINTER;
    // KT_INSIDE_LOG();
    emit sendDirection(direction);

    return 0;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onOpenCurrentFolder() {

    // 判断是否保存
    int code = judgeIfSave(true /* 不保存就清空*/);
    if (code) return code; // 取消或者没有保存成功，不执行下一步

    if (parameter->CurrentFolder.size() < 4) return KT_E_INVALIDARG;
    if (!QDir(parameter->CurrentFolder).exists()) {
        QMessageBox::information(nullptr, "KtdAutoCode",
                                 "The folder does not exist:" + parameter->CurrentFolder);
        return KT_E_FILE_EXISTS;
    }

    code = core->checkoutFileList();
    if (code) {
        qDebug() << "onOpenCurrentFolder() error: " << code;
        return code;
    }

    // 默认加载第一个
    if (parameter->fileList.size()) {
        parameter->CurrentFile = parameter->fileList[ 0 ]; //  文件

        return onOpenCurrentFile(); // 加载文件
    }
    else {
        onUpdateModel();             // 更新(清空)table
        parameter->CurrentFile = ""; // 清空当前文件名
        dialog->UpdateDialog();
    }

    return code;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onOpenCurrentFile() {
    // 判断是否保存
    int code = judgeIfSave(true /* 不保存就清空*/);
    if (code) return code; // 取消或者没有保存成功，不执行下一步

    if (parameter->CurrentFile.size() < 3) return KT_E_INVALIDARG;

    // 加载文件
    qDebug() << "parameter->CurrentFile =" << parameter->CurrentFile;
    // 加载文件
    QDir    dir(parameter->CurrentFolder);
    QString filePath = dir.filePath(parameter->CurrentFile);
    qDebug() << "filePath =" << filePath;

    code = onLoadModelFile(filePath);

    dialog->UpdateDialog();
    return code;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onLoadConfig() {
    if (!core) return KT_E_POINTER;
    // KT_INSIDE_LOG();

    core->configOfAppRead(); // 读取APP 用户配置
    parameter->dump(false);  // 不打印列表
    dialog->UpdateDialog();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOpen() {
    // KT_INSIDE_LOG();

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
int KtdAutoCodeCmd::onOpenWebsite() {
    QUrl url("http://www.kuntaisoft.cn");
    if (QDesktopServices::openUrl(url))
        qDebug() << "Website opened successfully.";
    else
        qDebug() << "Failed to open website.";
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOutputClear() {
    // KT_INSIDE_LOG();
    emit sendOutputClear();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOutputCopy() {
    // KT_INSIDE_LOG();
    emit sendOutputCopy();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOutputPaste() {
    // KT_INSIDE_LOG();
    emit sendOutputPaste();
    return 0;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onReplace(bool isReplace) {
    if (!core) return KT_E_POINTER;
    if (!dialog) return KT_E_POINTER;
    dialog->UpdateInfos();

    int code = core->folderFileTextReplace(isReplace); // 替换 or 搜索

    // 输出信息
    emit sendOutputStr(core->process_message_utf8());
    return code;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onSave() {
    if (!core) return KT_E_POINTER;
    if (!dialog) return KT_E_POINTER;

    dialog->UpdateInfos(); // 更新信息

    // 将table保存至table原有的文件夹OpenedFolder和文件名OpenedFile下
    if (parameter->OpenedFile.size() < 1) return KT_E_INVALIDARG; // 空文件名，不保存

    // 保存文件
    QString filePath = parameter->OpenedFolder + "/" + parameter->OpenedFile;
    int     code     = core->configOfClassSave(filePath);
    // 保存成功，将table的修改标志置0
    parameter->flagTableChanged = code;

    //  输出信息
    QString msg = QString("save file %1, code=%2").arg(filePath).arg(code);
    emit    sendOutputStr(msg);
    return code;
}
//--------------------------------------------------
void KtdAutoCodeCmd::onShowPrimarySideBar() {
    dialog->togglePrimarySideBar();
}
//------------------------------------------------
int KtdAutoCodeCmd::onShowDialog(int type) {
    qDebug() << __FUNCTION__ << type;
    if (!core) return 1; // error
    dialog->UpdateInfos();
    core->pretreat();
    return core->show_dialog(type);
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onSort() {
    // KT_INSIDE_LOG();
    if (!core) return KT_E_POINTER;

    KtCode err = core->sort();
    emit   dataTableChanged();
    return err;
}
//------------------------------------------------
void KtdAutoCodeCmd::onUpdateModel() {
    // KT_INSIDE_LOG();
    // load data in model
    if (parameter) {
        parameter->dump();
        parameter->spModelMain->loadData();                       // model
        KtinLoadDelegate::getInstance()->loadFromSwap(parameter); // 转移数据,非model
    }
    if (dialog) dialog->UpdateDialog(); // 界面更新、自动缩放
}
