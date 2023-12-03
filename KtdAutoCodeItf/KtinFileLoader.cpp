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
#include <QProcessEnvironment>
#include <QStandardPaths>

// Ktin
#include "KtinFileLoader.h"

#include "KtinInclude.h"

//------------------------------------------------------
KtinFileLoader::KtinFileLoader(QString fileName)
    : _fileName(fileName) {
}
//------------------------------------------------------
KtinFileLoader::~KtinFileLoader() {
}
//------------------------------------------------------
void KtinFileLoader::asyncLoad(const KtdAutoCodeParam* param) {
    // This is to avoid multiple loading in parallel
    if (nullptr != _file) {
        qDebug() << "Previous file loading is still in progress. Try later.";
        return;
    }

    // TODO 自定义路径
    QString dataPath = QProcessEnvironment::systemEnvironment().value("T_ROOT");
    if (dataPath.length() == 0) {
        dataPath = "E:\\KtRootViewer\\data\\AutoCode";
    }

    QDir dir(dataPath); // dir
                        // file
    QString fileName = dir.path() + "/" + _fileName;
    _file            = new QFile(fileName, this);

    qDebug() << __FUNCTION__ << "About to load from file " << fileName;

    if (!_file->exists()) {
        qDebug() << __FUNCTION__ << fileName << " does not exist";
        _file->deleteLater();
        _file = nullptr;
        emit error(fileName + " does not exist");
        return;
    }

    if (!_file->open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << __FUNCTION__ << "Error when opening " << fileName;
        _file->deleteLater();
        _file = nullptr;
        emit error("Error when opening " + fileName);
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
