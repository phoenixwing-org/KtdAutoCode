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
#include <QFileDialog>

// Kt
#include "KtdAutoCodeCmd.h"
#include "KtdAutoCodeUI.h"
#include "KtdAutoCodeView.h"
#include "KtdLicense.h"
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

    // 许可控制
    {
        KtdLicense license;
        QString    licErr;
        // 检查License
        if (!license.isFeatureLicensed("KAC", licErr)    // 自动代码许可
            || !license.isFeatureLicensed("KML", licErr) // 机器许可
        ) {
            qDebug() << __FUNCTION__ << licErr;
            dialog->setEnabled(false);                              // 将QWidget设置为不可用
            QMessageBox::critical(dialog, "License Error", licErr); // 弹出错误信息
        }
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

    onLoadConfig(); // 界面OK， load config

    // TODO 临时调试加载
    parameter->setDebugData(); // 设置临时数据

    onLoadModelFile(parameter->CurrentFile); // 加载临时数据

    return _build;
}
//------------------------------------------------
QString KtdAutoCodeCmd::getIID() const {
    return IID_CMD_KtdAutoCodeCmd;
}
//------------------------------------------------
int KtdAutoCodeCmd::onAction(const QString& iid, const QString& value) {
    if (nullptr == dialog) return 123456;

    if (0 == iid.compare("cn.kt.doc.AutoCode.View.open")) {
        return onOpen();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.toolExpand.save")) {
        return onSave();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.View.refresh")) {
        return dialog->UpdateDialog();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.PrimarySideBar")) {
        onShowPrimarySideBar();
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.ActionExtendPanel")) {
        if (dialog) dialog->toggleActionExtendPanel("cn.kt.doc.AutoCode.ActionExtendPanel");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.TablePanel")) {
        if (dialog) dialog->toggleTablePanel("cn.kt.doc.AutoCode.TablePanel");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.control.panel")) {
        if (dialog) dialog->toggleControlPanel("cn.kt.doc.AutoCode.control.panel");
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.PropertyPanel")) {
        if (dialog) dialog->togglePropertyPanel("cn.kt.doc.AutoCode.PropertyPanel"); // toggle
    }
    else if (0 == iid.compare("cn.kt.doc.AutoCode.OutputPanel")) {
        if (dialog) dialog->toggleOutputPanel("cn.kt.doc.AutoCode.OutputPanel"); // toggle
    }
    else if (0 == iid.compare(KT_IID_ACTION_KtwBasePanel_close)) {
        if (dialog) dialog->closePrimarySideBar(); // close PrimarySideBar
    }
    else {
        KT_DEBUG_FUNCTION_NAME_QT() << "Error: No Action for " << iid;
        return KT_E_INVALIDARG;
    }
    return 0;
}
//------------------------------------------------
int KtdAutoCodeCmd::onLoadModelFile(const QString& filePath) {
    if (!parameter) return KT_E_POINTER;
    KT_DEBUG_FUNCTION_NAME_QT();
    KtinError error;

    parameter->CurrentFile = filePath;
    // fetch data from network and/or file
    KtinLoadDelegate::getInstance()->fetchData(filePath, &error);

    if (error.error != KtinError::NoError) {
        emit errorDetected(error.errorString());
        return KT_E_FILE_OPEN;
    }
    return 0;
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

    QString folderPath = parameter->CurrentFolder;
    int     code       = 0;

    //    check path
    //  if (!folderPath.isEmpty()) {
    //      QDir dir(folderPath);
    //      if (!dir.exists()) folderPath = "";
    //  }

    // get user select file path
    QString filePath = QFileDialog::getOpenFileName(
        dialog, tr("Select Dialog"), folderPath, tr("Json Table Files (*.json *.csv);;All(*.*)"));
    if (!filePath.isEmpty()) {
        // do not update dialog
        code             = onLoadModelFile(filePath);
        QString fileName = filePath.right(filePath.length() - filePath.lastIndexOf("/") - 1);
        emit    sendUpdateFooter(fileName);
    }
    qDebug() << "KtdAutoCodeCmd::onOpen" << filePath;

    return code;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onSave() {
    KT_DEBUG_FUNCTION_NAME_QT();
    if (!core) return KT_E_POINTER;

    core->calculate(); // 仅供测试CLI调用VB

    return core->configOfClassSave(parameter->CurrentFile);
}
//--------------------------------------------------
void KtdAutoCodeCmd::onShowPrimarySideBar() {
    dialog->togglePrimarySideBar();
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
