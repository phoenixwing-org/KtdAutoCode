/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeFactory.cpp
 */

// Kt
#include "KtdAutoCodeFactory.h"
#include "KtdAutoCodeCmd.h"

//------------------------------------------------
KtdAutoCodeFactory::KtdAutoCodeFactory()
    : KtdBaseFactory() {
    // KT_DEBUG_FUNCTION_NAME_QT();
}
//------------------------------------------------
KtdAutoCodeFactory::~KtdAutoCodeFactory() {
    // KT_DEBUG_FUNCTION_NAME_QT();
}
//------------------------------------------------
KtdBaseCmd* KtdAutoCodeFactory::commandCreate() {
    try {
        return (new KtdAutoCodeCmd()); // new a command
    }
    catch (...) {
        return nullptr; // find error
    }
}
//------------------------------------------------
QString KtdAutoCodeFactory::getIID() const {
    return "cn.kt.factory.DocImage";
}
//------------------------------------------------
int KtdAutoCodeFactory::viewCreate(KtdBaseView** oppView) {
    if (nullptr == oppView) return 3200;
    *oppView           = nullptr;
    KtdAutoCodeView* p = new KtdAutoCodeView();
    if (nullptr == p) return 3202;
    *oppView = p;
    return 0;
}
//------------------------------------------------
int KtdAutoCodeFactory::viewRelease(KtdBaseView** ippView) {

    if (nullptr == ippView) return 3201;
    KtdBaseView* pView = *ippView;
    if (nullptr == pView) return 0;
    if (pView->getIID() != IID_VIEW_KtdAutoCodeView) return 3202;
    delete pView;
    pView = nullptr;
    return 0;
}
