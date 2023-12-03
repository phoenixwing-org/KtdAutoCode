/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeDelegate.cpp
 */

// std
#include <memory>

// Qt
#include <QProcess>
#include <QProcessEnvironment>

// Kt
#include "KtdAutoCodeDelegate.h"
#include "KtinError.h"

// Kt inside
#include "KtinInclude.h"

using namespace std;

std::unique_ptr<KtdAutoCodeDelegate> KtdAutoCodeDelegate::_instance{nullptr};
//------------------------------------------------
KtdAutoCodeDelegate::KtdAutoCodeDelegate() {
}
//------------------------------------------------
KtdAutoCodeDelegate::~KtdAutoCodeDelegate() {
}
//------------------------------------------------
std::unique_ptr<KtdAutoCodeDelegate>& KtdAutoCodeDelegate::getInstance() {
    if (nullptr == _instance) {
        _instance.reset(new KtdAutoCodeDelegate());
    }
    return _instance;
}