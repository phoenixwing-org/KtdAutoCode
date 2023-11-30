/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodePlugin.cpp
 */

// Qt
#include <QDebug>

// Kt
#include "KtdAutoCodeCmd.h"
#include "KtdAutoCodeFactory.h"
#include "KtdAutoCodePlugin.h"
#include "KtdToolbarLoader.h"

// inside
#include "KtinInclude.h"

//--------------------------------------------------------------------
KtdAutoCodePlugin::KtdAutoCodePlugin() {
}
//--------------------------------------------------------------------
KtdAutoCodePlugin::~KtdAutoCodePlugin() {
}
//--------------------------------------------------------------------
KtString KtdAutoCodePlugin::getIID() const {
    return IID_PLUGIN_KtdAutoCode;
}
//--------------------------------------------------------------------
int KtdAutoCodePlugin::registerActions() {
    // load toolbar buttons
    KtCode           code = 0;
    KtdToolbarLoader loader;

    code = loader.loadToolbarButton(KT_FILE_TOOLBAR_KtdAutoCode); // json

    if (code != 0) {
        qDebug() << "loadToolbarButton(), find error1, code =" << code
                 << ", message: " << loader.ErrMsg;
    }
    return code;
}
//--------------------------------------------------------------------
KtCode KtdAutoCodePlugin::registerPlugin() {
    KT_DEBUG_FUNCTION_NAME_QT();
    this->registerActions(); // register actions
    // register sub command class
    KtCode code = KtdBaseCmd::registerClass("KtdAutoCodeCmd",
                                            (PTRCreateObject)KtdAutoCodeFactory::commandCreate);
    return code;
}
