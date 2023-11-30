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

// KtdAutoCode
#include "../KtdAutoCodeItf/public/KtdAutoCodeCore.h"
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"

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
    _propParam      = parameter->propParam;
}
//------------------------------------------------
KtdAutoCodeCmd::~KtdAutoCodeCmd() {
    parameter->registerWrite(); // write param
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

    // read
    parameter->registerRead(); // read param

    // dialog
    dialog            = new KtdAutoCodeView(parent);
    _build            = this->bind(dialog);
    dialog->parameter = parameter;
    dialog->core      = core;

    if (0 == _build) {
        _build = dialog->build();

        dialog->show();
    }

    // pass action
    connect(dialog, SIGNAL(sendAction(QString, QString)), this, SLOT(onAction(QString, QString)),
            Qt::QueuedConnection);

    connect(dialog, SIGNAL(sendLoadFile(QString)), this, SLOT(onLoadFile(QString)),
            Qt::QueuedConnection);

    connect(this, SIGNAL(sendUpdateFooter(QString)), dialog, SLOT(onFooterMessage(QString)),
            Qt::QueuedConnection);

    return _build;
}
//------------------------------------------------
QString KtdAutoCodeCmd::getIID() const {
    return IID_CMD_KtdAutoCodeCmd;
}
//------------------------------------------------
int KtdAutoCodeCmd::onAction(const QString& iid, const QString& value) {
    KT_DEBUG_FUNCTION_NAME_QT() << iid << "," << value;
    if (nullptr == dialog) return 123456;

    if (0 == iid.compare("cn.kt.doc.KtdAutoCodeView.open")) {
        onOpen();
    }
    else if (0 == iid.compare("cn.kt.doc.KtdAutoCodeView.refresh")) {
        dialog->UpdateDialog();
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.PrimarySideBar")) {
        onShowPrimarySideBar();
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.ActionExtendPanel")) {
        if (dialog) dialog->toggleActionExtendPanel("cn.kt.doc.receiver.ActionExtendPanel");
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.TablePanel")) {
        if (dialog) dialog->toggleTablePanel("cn.kt.doc.receiver.TablePanel");
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.control.panel")) {
        if (dialog) dialog->toggleImageControlPanel("cn.kt.doc.receiver.control.panel");
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.PropertyPanel")) {
        if (dialog) dialog->togglePropertyPanel("cn.kt.doc.receiver.PropertyPanel"); // toggle
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.OutputPanel")) {
        if (dialog) dialog->toggleOutputPanel("cn.kt.doc.receiver.OutputPanel"); // toggle
    }
    else if (0 == iid.compare("cn.kt.doc.receiver.closeChildPanel")) {
        if (dialog) dialog->closePrimarySideBar(); // close PrimarySideBar
    }
    return 0;
}
//--------------------------------------------------
int KtdAutoCodeCmd::onLoadFile(QString filePath) {
    // do not check parameter and core, must be not null
    KT_DEBUG_FUNCTION_NAME_QT() << filePath;

    int code = 0;
    if (filePath.isEmpty()) {
        code = KT_E_FILE_EXISTS;
    }
    else {
        // set param
        parameter->FilePath = filePath;
        parameter->FileName = "";

        // parse to KtmListOfTemp
        code = core->parseFileToData();
    }

    // update dialog
    if (0 == code) dialog->UpdateDialog();
    return code;
}
//---------------------------------------------------------------
int KtdAutoCodeCmd::onOpen() {
    KT_DEBUG_FUNCTION_NAME_QT();

    QString folderPath;
    int     code = 0;

    //    check path
    QDir dir(folderPath);
    if (!dir.exists()) dir.mkpath(folderPath);

    // get user select file path
    QString filePath = QFileDialog::getOpenFileName(dialog, tr("Select Dialog"), folderPath,
                                                    tr("Json Table Files (*.json);;All(*.*)"));
    if (!filePath.isEmpty()) {
        // do not update dialog
        code             = onLoadFile(filePath);
        QString fileName = filePath.right(filePath.length() - filePath.lastIndexOf("/") - 1);
        emit    sendUpdateFooter(fileName);
    }
    qDebug() << "KtdAutoCodeCmd::onOpen" << filePath;

    return code;
}
//--------------------------------------------------
void KtdAutoCodeCmd::onShowPrimarySideBar() {
    dialog->togglePrimarySideBar();
}
