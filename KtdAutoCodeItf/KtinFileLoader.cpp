/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtinFileLoader.cpp
 * @version		V1.0
 * @brief		File loader
 */

// Qt
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QStandardPaths>

// Ktin
#include "KtinFileLoader.h"

#include "KtinInclude.h"

//------------------------------------------------------
KtinFileLoader::KtinFileLoader()
    : _filePath() {
}
//------------------------------------------------------
KtinFileLoader::~KtinFileLoader() {
}
//------------------------------------------------------
void KtinFileLoader::asyncLoad(const QString& filePath) {
    if (filePath.length() <= 0) return;
    KT_DEBUG_FUNCTION_NAME_QT();
    // This is to avoid multiple loading in parallel
    if (nullptr != _file) {
        qDebug() << "Previous file loading is still in progress. Try later.";
        return;
    }

    // file
    _filePath = filePath;
    _file     = new QFile(filePath, this);

    qDebug() << __FUNCTION__ << "About to load from file " << filePath;

    if (!_file->exists()) {
        qDebug() << __FUNCTION__ << filePath << " does not exist";
        _file->deleteLater();
        _file = nullptr;
        emit error(filePath + " does not exist");
        return;
    }

    if (!_file->open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << __FUNCTION__ << "Error when opening " << filePath;
        _file->deleteLater();
        _file = nullptr;
        emit error("Error when opening " + filePath);
        return;
    }

    emit ready();
}
//------------------------------------------------------
QByteArray KtinFileLoader::doLoad(KtinError* err) {
    if (nullptr == _file || !_file->isOpen()) {
        qDebug() << __FUNCTION__ << "Attempt to read from a invalid file handler";
        if (nullptr != _file) {
            _file->deleteLater();
            _file = nullptr;
        }
        return QByteArray();
    }

    QByteArray data = _file->readAll();
    if (data.isNull() || data.isEmpty()) {
        qDebug() << __FUNCTION__ << "IO error or empty file " << _file->fileName();
        KT_ERROR(err, KtinError::IOError, "IO error or empty file " + _file->fileName())
    }
    _file->close();
    _file->deleteLater();
    _file = nullptr;
    return data;
}
