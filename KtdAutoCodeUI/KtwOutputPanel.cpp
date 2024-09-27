/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtwOutputPanel.cpp
 */

// Qt
#include <QCheckBox>
#include <QLabel>
#include <QTextEdit>
#include <QVBoxLayout>

// Kt
#include "KtdActionParam.h"
#include "KtwActionToolbar.h"
#include "KtwOutputPanel.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------
KtwOutputPanel::KtwOutputPanel(QWidget* parent)
    : KtwBasePanel(parent)
    , _layout(nullptr)
    , _labelTitle(nullptr)
    , _title1()
    , _textBox(nullptr) {
}
//--------------------------------------------------------
KtwOutputPanel::~KtwOutputPanel() {
    _layout     = nullptr;
    _labelTitle = nullptr;
    _textBox    = nullptr;
}
//--------------------------------------------------------
KtCode KtwOutputPanel::build() {
    if (_windowLayout) return 0; // only create once

    KtwBasePanel::setTitle(tr("OUTPUT"));
    KtwBasePanel::setMinimumHeight(150);
    KtwBasePanel::setBaseSize(600, 300);
    // KtwBasePanel::setIcon("cn.kt.doc.AutoCode.Panel.Output.svg"); // icon
    KtCode code = KtwBasePanel::build(); // build

    // toolbar
    {
        KtwActionToolbar* toolbar = new KtwActionToolbar(this);
        toolbar->_toolButtonStyle = Qt::ToolButtonIconOnly;
        toolbar->_iconSize        = QSize(20, 20);

        // build toolbar by iid
        code = toolbar->build(KT_IID_TOOLBAR_KtdAutoCode_Output, KtwActionToolbar::HorizontalIcon);
        KtwBasePanel::addTitleWidget(toolbar, 1);

        // pass action signal
        connect(toolbar, &KtwActionToolbar::sendAction,
                [ = ](const QString& iid, const QString& value) {
                    // debug
                    qDebug() << iid << "," << value;
                    emit sendAction(iid, value);
                });

        // check box
        QCheckBox* checkBoxAutoClear = new QCheckBox("Auto Clear", this);
        KtwBasePanel::addTitleWidget(checkBoxAutoClear, 0);
        QCheckBox* checkBoxPrintCodes = new QCheckBox("Print Codes", this);
        KtwBasePanel::addTitleWidget(checkBoxPrintCodes, 0);
    }

    // 主框架
    QFrame* center = new QFrame(this);
    KtwBasePanel::addWidget(center, 1); // add to layout

    // 创建一个 QVBoxLayout 作为窗口的布局
    QVBoxLayout* layout = new QVBoxLayout(center);
    // 创建一个 QTextEdit 控件
    _textBox = new QTextEdit(center);
    // 将 QTextEdit 控件添加到布局中
    layout->addWidget(_textBox);

    _textBox->setStyleSheet("background-color:#FFFFFF;border:none");
    _textBox->setPlainText("==>\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleFrm\\IdentityCard\\Objects OK\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleFrm\\KTCTestSampleCatalog.m\\Objects OK\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleFrm\\KTCTestSampleUI.m\\Objects OK\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleInterfaces\\IdentityCard\\Objects OK\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleInterfaces\\KTCTestSampleItf.m\\Objects OK\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleTlb\\IdentityCard\\Objects OK\n\
Delete E:\\workspace\\KTCTestSample\\KTCTestSampleTlb\\KTCTestSampleAdn.m\\Objects\n\
 <=  Delete complete.A total of 7 Objects folders were deleted.\n\
 ==> \n\
 <= Delete complete.A total of 0 OBJ files were deleted.");

    // text_edit->setWordWrap(true);

    return 0;
}
//--------------------------------------------------------
QString KtwOutputPanel::getTextBox() {
    KT_DEBUG_FUNCTION_NAME_QT();
    return _textBox->toPlainText();
}
//--------------------------------------------------------
void KtwOutputPanel::setTextBox(QString text) {
    KT_DEBUG_FUNCTION_NAME_QT();
    _textBox->setPlainText(text);
}
