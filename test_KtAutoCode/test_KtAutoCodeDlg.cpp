#include "test_KtAutoCodeDlg.h"

#include "./ui_test_KtAutoCodeDlg.h"
#include <QApplication>
#include <QDebug>
#include <QMessageBox>

//----------------------------------------
test_KtAutoCodeDlg::test_KtAutoCodeDlg(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::test_KtAutoCodeDlg)
    , parameter(nullptr) {
    ui->setupUi(this);

    connect(ui->pushButtonApply, &QPushButton::clicked, [ = ]() { emit apply(); });
    connect(ui->pushButtonClear, &QPushButton::clicked, [ = ]() { emit clear(); });
    connect(ui->pushButtonRemoveFiles, &QPushButton::clicked, [ = ]() { emit removeFiles(); });
}
//----------------------------------------
test_KtAutoCodeDlg::~test_KtAutoCodeDlg() {
    delete ui;
}
//----------------------------------------
void test_KtAutoCodeDlg::clearMessage() {
    ui->textEditMessage->clear();
}
//----------------------------------------
void test_KtAutoCodeDlg::showMessage(const QString& msg) {
    ui->textEditMessage->append(msg);
}
//----------------------------------------
int test_KtAutoCodeDlg::UpdateDialog() {
    if (NULL == parameter) return 0;

    //===========================================
    // Kt Auto Code: Param Update QT Dialog
    //===========================================

    // START KEVIN CAA WIZARD SECTION test_KtAutoCode QT UPDATE DIALOG

    // clang-format off

    // 1, KevinString, Note 1
    ui->lineEditKevinString->setText( parameter->KevinString);

    // 2, KevinCounter, Note 3
    ui->spinBoxKevinCounter->setValue(parameter->KevinCounter);

    // 3, KevinLength, Note 4
    ui->doubleSpinBoxKevinLength->setValue(parameter->KevinLength);

    // 100, ErrorCode, Note 100,NO ACTION, ,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION test_KtAutoCode QT UPDATE DIALOG

    //===========================================

    UpdateSensitivity();

    return 0;
}
//----------------------------------------
int test_KtAutoCodeDlg::UpdateInfos() {
    if (NULL == parameter) return 0;

    //===========================================
    // Kt Auto Code: Param Update QT param
    //===========================================

    // START KEVIN CAA WIZARD SECTION test_KtAutoCode QT UPDATE INFORS

    // clang-format off

    // 1, KevinString, Note 1
    parameter->KevinString = ui->lineEditKevinString->text();

    // 2, KevinCounter, Note 3
    parameter->KevinCounter = ui->spinBoxKevinCounter->value();

    // 3, KevinLength, Note 4
    parameter->KevinLength = ui->doubleSpinBoxKevinLength->value();

    // 100, ErrorCode, Note 100,NO ACTION, ,0

    // clang-format on
    // END KEVIN CAA WIZARD SECTION test_KtAutoCode QT UPDATE INFORS

    //===========================================

    return 0;
}
//----------------------------------------
void test_KtAutoCodeDlg::UpdateSensitivity() {
    // TODO: Place your sensitivity and visibility code here.
}
