/**
 * @copyright   Kevin
 * @license     MIT
 * @author      Kevin
 * @file        test_KtAutoCodeCmd.cpp
 */
// Qt
#include <QDebug>

// kevin
#include "test_KtAutoCodeCmd.h"
#include "test_KtAutoCodeCore.h"
#include "test_KtAutoCodeDlg.h"
#include "test_KtAutoCodeParam.h"

test_KtAutoCodeDlg* g_dialog = nullptr; // 公共变量

/**
 * @brief 自定义消息处理程序
 * @param[in] type message type
 * @param[in] context context
 * @param[in] msg message
 */
void myMessageOutput(QtMsgType type, const QMessageLogContext& context, const QString& msg) {

    if (g_dialog == nullptr) return;
    g_dialog->showMessage(msg);
    return;

    QByteArray localMsg = msg.toLocal8Bit();
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "Debug: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line,
                context.function);
        break;
    case QtInfoMsg:
        fprintf(stderr, "Info: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line,
                context.function);
        break;
    case QtWarningMsg:
        fprintf(stderr, "Warning: %s (%s:%u, %s)\n", localMsg.constData(), context.file,
                context.line, context.function);
        break;
    case QtCriticalMsg:
        fprintf(stderr, "Critical: %s (%s:%u, %s)\n", localMsg.constData(), context.file,
                context.line, context.function);
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line,
                context.function);
        abort();
    }
}

//------------------------------------------------
test_KtAutoCodeCmd::test_KtAutoCodeCmd(QObject* parent)
    : QObject(parent)
    , core(NULL)
    , parameter(NULL)
    , dialog(NULL) {

    // qDebug() << "test_KtAutoCodeCmd::test_KtAutoCodeCmd()";

    // 安装消息处理程序
    qInstallMessageHandler(myMessageOutput);

    //  new
    parameter = new test_KtAutoCodeParam();
    core      = new test_KtAutoCodeCore();
    // set value
    core->parameter = parameter;
}
//------------------------------------------------
test_KtAutoCodeCmd::~test_KtAutoCodeCmd() {
    // qDebug() << "test_KtAutoCodeCmd::~test_KtAutoCodeCmd()";
    //  delete
    KevinDelete(parameter);
    KevinDelete(core);

    g_dialog = nullptr;
    // only set NULL
    KevinSetNULL(dialog);
}
//------------------------------------------------
int test_KtAutoCodeCmd::buildDialog() {
    // qDebug() << "test_KtAutoCodeCmd::buildDialog()";
    if (NULL != dialog) {
        return 0;
    }

    // dialog
    dialog   = new test_KtAutoCodeDlg();
    g_dialog = dialog;

    dialog->parameter = parameter;
    dialog->UpdateDialog();

    // connect
    connect(dialog, SIGNAL(apply()), this, SLOT(onApply()));
    connect(dialog, SIGNAL(clear()), this, SLOT(onClear()));
    connect(dialog, SIGNAL(removeFiles()), this, SLOT(onRemoveFiles()));

    return 0;
}
//------------------------------------------------
void test_KtAutoCodeCmd::debug(const QString& iMsg) {
    qDebug() << "Hello to test_KtAutoCodeCmd. msg = " << iMsg;
}
//------------------------------------------------
test_KtAutoCodeDlg* test_KtAutoCodeCmd::giveMyPanel() const {
    return dialog;
}
//------------------------------------------------
int test_KtAutoCodeCmd::onApply() {
    qDebug() << __FUNCTION__;
    if (!core) return 1; // error

    dialog->UpdateInfos();

    int code = 0;
    code     = core->pretreat();
    code     = core->calculate();

    return code;
}
//------------------------------------------------
int test_KtAutoCodeCmd::onClear() {
    dialog->clearMessage();
    return 0;
}
//------------------------------------------------
int test_KtAutoCodeCmd::onRemoveFiles() {

    dialog->UpdateInfos();

    return core->removeFiles();
}
