/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2023
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeCore.cpp
 */
// Qt
#include <QDataStream>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QString>

// QJson
#include <QByteArray>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

// Kt
#include "public/KtdAutoCodeCore.h"
#include "public/KtdAutoCodeItem.h"
#include "public/KtdAutoCodeParam.h"
#include "public/KtdAutoCodeTableModel.h"
#include "public/KtinError.h"

// cli header
#include "KtaAutoCodeCli.h"

// 3rd
#include "spdlog/spdlog.h"

// Kt inside
#include "KtdAutoCodeCore.h"
#include "KtinInclude.h"

//------------------------------------------------
KtdAutoCodeCore::KtdAutoCodeCore()
    : parameter(NULL)
    , _pretreat(1000)
    , _codeCli(nullptr) {
    // KT_INSIDE_LOG();
    _codeCli = std::make_shared<KtaAutoCodeCli>();
}
//------------------------------------------------
KtdAutoCodeCore::~KtdAutoCodeCore() {
    _codeCli = nullptr;

    // KTSetNULL(parameter); // outside
}
//------------------------------------------------
KtCode KtdAutoCodeCore::calculate() {
    KT_INSIDE_LOG();

    return 1; // unfinished
}
//--------------------------------------------------------------------
KtCode KtdAutoCodeCore::configOfAppRead() {
    if (!parameter) return KT_E_INVALIDARG;
    // 默认位置 C:\Users\xxx\AppData\Roaming\Kuntai\KtAutoCode\KtAutoCodeUserData.json

    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir    dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/Kuntai/" + KT_APPNAME_KtAutoCode);
    QString fileName = dir.path() + "/" + KT_FILE_KtAutoCode_CONFIG;
    QFile   file(fileName);

    // log
    spdlog::info("To load config from file [{0}]", fileName.toLocal8Bit().constData());

    if (!file.exists()) {
        qDebug() << __FUNCTION__ << fileName << " does not exist";
        // KT_ERROR(err, KtinError::FileNotExists, fileName + " does not exist")
        return KT_E_FILE_EXISTS;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << __FUNCTION__ << "Error when opening " << fileName;
        // TODO  KT_ERROR(err, KtinError::IOError, "Error when opening " + fileName)
        return KT_E_FILE_OPEN;
    }

    QByteArray data = file.readAll();
    if (file.isOpen()) file.close();

    if (data.isNull() || data.isEmpty()) {
        qDebug() << __FUNCTION__ << "IO error or empty file " << fileName;
        // TODO KT_ERROR(err, KtinError::IOError, "IO error or empty file " + fileName)
        return KT_E_FILE_PARSE;
    }

    QJsonParseError jsonErr;
    QJsonDocument   doc = QJsonDocument::fromJson(data, &jsonErr);

    if (doc.isNull()) {
        qDebug() << __FUNCTION__ << " Error while loading json document: " << jsonErr.errorString();
        // TODO   KT_ERROR(err, KtinError::JsonParseError, "Parsing JSON error: " +
        // jsonErr.errorString())
        return KT_E_FILE_PARSE;
    }

    if (!doc.isObject()) {
        qDebug() << __FUNCTION__ << " Loaded json document is not object";
        // TODO KT_ERROR(err, KtinError::InvalidFileFormat, "Invalid JSON data")
        return KT_E_FILE_PARSE;
    }

    // load data into member variables
    QJsonObject jsRoot       = doc.object();
    parameter->CurrentFolder = jsRoot[ "operateDirectory" ].toString();
    parameter->SearchStr     = jsRoot[ "stringSearch" ].toString();
    parameter->ReplaceStr    = jsRoot[ "stringReplace" ].toString();

    // directories
    if (jsRoot[ "directories" ].isArray()) {
        QJsonArray jsonArray = jsRoot[ "directories" ].toArray();

        // 使用范围for循环遍历QJsonArray
        for (const auto& element : jsonArray) {
            parameter->RecentFolders.prepend(element.toString());
        }
    }
    qDebug() << " directories" << parameter->RecentFolders;

    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAutoCodeCore::configOfAppSave(KtinError* err) {
    if (!parameter) return KT_E_INVALIDARG;
    // 获取配置文件路径
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    // 创建文件夹
    QDir dir(configPath);
    dir.cdUp();
    dir.setPath(dir.path() + "/Kuntai/" + KT_APPNAME_KtAutoCode);
    qDebug() << __FUNCTION__ << "Directory to write Item configuration: " << dir.path();

    //  如果目录不存在，则创建它
    if (!dir.exists()) {
        qDebug() << __FUNCTION__ << dir.path() << " does not exist.";
        // 创建目录
        if (!dir.mkpath(dir.path())) {
            qDebug() << __FUNCTION__ << dir.path() << " cannot be created.";
            return KT_E_FAIL;
        }
        else {
            qDebug() << __FUNCTION__ << dir.path() << " created.";
        }
    }

    // 打开文件
    QString filePath = dir.absolutePath() + "/" + KT_FILE_KtAutoCode_CONFIG;
    QFile   fileToWrite(filePath);

    // 如果无法打开文件，则抛出异常
    if (!fileToWrite.open(QIODevice::WriteOnly | QIODevice::Text)) {
        KT_ERROR(err, KtinError::IOError, "Cannot open file " + filePath);
        return KT_E_FILE_OPEN;
    }
    // serialize the data into json
    QJsonObject jsRoot{{"defaultEncoding", "utf8"},
                       {"version", "4.0"},
                       {"operateDirectory", parameter->CurrentFolder},
                       {"stringSearch", parameter->SearchStr},
                       {"stringReplace", parameter->ReplaceStr}};

    // QJsonObject jsObj;
    // QJsonArray jsonArray = QJsonArray::fromStringList(parameter->RecentFolders);
    QStringList reversedFolders = parameter->RecentFolders;
    std::reverse(reversedFolders.begin(), reversedFolders.end());
    QJsonArray jsonArray = QJsonArray::fromStringList(reversedFolders);
    jsRoot.insert("directories", jsonArray);

    QJsonDocument doc(jsRoot); // doc
    QByteArray    data = doc.toJson(QJsonDocument::Indented);
    if (0 > fileToWrite.write(data)) {
        KT_ERROR(err, KtinError::IOError, "Error writing to file " + filePath);
        if (fileToWrite.isOpen()) fileToWrite.close();
        return KT_E_FAIL;
    }

    fileToWrite.flush();
    fileToWrite.close();
    return 0;
}
//--------------------------------------------------------------------
KtCode KtdAutoCodeCore::configOfClassSave(const QString& filePath, KtinError* err) {
    if (!parameter) return KT_E_INVALIDARG;
    QString filePathTarget = filePath;
    { // 获取配置文件路径
        QFileInfo fileInfo(filePath);
        if (fileInfo.suffix().toLower() != "json") {
            qDebug() << __FUNCTION__ << filePath << " suffix is not json. add json suffix.";
            if (!fileInfo.suffix().toLower().isEmpty()) {
                int lastDotIndex = filePathTarget.lastIndexOf('.');
                filePathTarget   = filePathTarget.left(lastDotIndex);
            }
            filePathTarget.append(".json");
            // return KT_E_INVALIDARG;
        }
    }
    qDebug() << __FUNCTION__ << " write to " << filePathTarget;
    parameter->dump(false);

    // 打开文件
    QFile fileToWrite(filePathTarget);

    // 如果无法打开文件，则抛出异常
    if (!fileToWrite.open(QIODevice::WriteOnly | QIODevice::Text)) {
        KT_ERROR(err, KtinError::IOError, "Cannot open file " + filePathTarget);
        return KT_E_FILE_OPEN;
    }
    // serialize the data into json
    QJsonObject jsRoot{{"type", "100106"},
                       {"version", "4.0"},
                       {"NamePrefix", parameter->NamePrefix},
                       {"NameMiddle", parameter->NameMiddle},
                       {"NameSpace", parameter->NameSpace},
                       {"AppendFunction", parameter->AppendFunction}};

    // 获得数组
    KtdAutoCodeModelBackend& backend = parameter->spModelMain->getModelBackend();
    if (0) {
        QJsonArray jsArr;
        for (size_t i = 0; i < backend.size(); i++) {
            std::unique_ptr<KtdAutoCodeItem>& item = backend[ i ];
            if (!item) continue;
            // Json 数组
            QJsonObject jsObj;

            // clang-format off

        jsObj.insert("NameSuffix", item->NameSuffix);         // 1
        jsObj.insert("ID", item->ID);                         // 2
        jsObj.insert("Name", item->Name);                     // 3
        jsObj.insert("ParamString", item->ParamString);       // 4
        jsObj.insert("DataType", item->DataType);             // 5
        jsObj.insert("TCKind", item->TCKind);                 // 6
        jsObj.insert("DefaultValue", item->DefaultValue);     // 7
        jsObj.insert("CATAttrInOut", item->CATAttrInOut);     // 8
        jsObj.insert("IsList", item->IsList);                 // 9
        jsObj.insert("IsOnTree", item->IsOnTree);             // 10
        jsObj.insert("Component", item->Component);           // 11
        jsObj.insert("ComponentCount", item->ComponentCount); // 12
        jsObj.insert("IsParamDlg", item->IsParamDlg);         // 13
        jsObj.insert("Unit", item->Unit);                     // 14
        jsObj.insert("Author", item->Author);                 // 15
        jsObj.insert("CreateDate", item->CreateDate);         // 16
        jsObj.insert("Notes", item->Notes);                   // 17

            // clang-format on

            jsArr.append(jsObj);
        }

        // configurations
        jsRoot.insert("configurations", jsArr);
    }
    else {
        // headers数组
        QJsonArray headersArray;
        headersArray.append("NameSuffix");
        headersArray.append("ID");
        headersArray.append("Name");
        headersArray.append("ParamString");
        headersArray.append("DataType");
        headersArray.append("TCKind");
        headersArray.append("DefaultValue");
        headersArray.append("CATAttrInOut");
        headersArray.append("IsList");
        headersArray.append("IsOnTree");
        headersArray.append("Component");
        headersArray.append("ComponentCount");
        headersArray.append("IsParamDlg");
        headersArray.append("Unit");
        headersArray.append("Author");
        headersArray.append("CreateDate");
        headersArray.append("Notes");

        // data数组
        QJsonArray dataArray;
        for (size_t i = 0; i < backend.size(); i++) {
            std::unique_ptr<KtdAutoCodeItem>& item = backend[ i ];
            if (!item) continue;

            QJsonArray itemData;
            itemData.append(item->NameSuffix);
            itemData.append(item->ID);
            itemData.append(item->Name);
            itemData.append(item->ParamString);
            itemData.append(item->DataType);
            itemData.append(item->TCKind);
            itemData.append(item->DefaultValue);
            itemData.append(item->CATAttrInOut);
            itemData.append(item->IsList);
            itemData.append(item->IsOnTree);
            itemData.append(item->Component);
            itemData.append(item->ComponentCount);
            itemData.append(item->IsParamDlg);
            itemData.append(item->Unit);
            itemData.append(item->Author);
            itemData.append(item->CreateDate);
            itemData.append(item->Notes);

            dataArray.append(itemData);
        }

        // headers、data
        jsRoot.insert("headers", headersArray);
        jsRoot.insert("data", dataArray);
    }

    QJsonDocument doc(jsRoot); // doc

    QString jsonString = doc.toJson(QJsonDocument::Compact); // 紧凑格式json字符串

    // QByteArray data = doc.toJson(QJsonDocument::Indented); // 非紧凑格式json
    //  if (0 > fileToWrite.write(data)) {
    if (0 > fileToWrite.write(jsonString.toUtf8())) {
        KT_ERROR(err, KtinError::IOError, "Error writing to file " + filePathTarget);
        if (fileToWrite.isOpen()) fileToWrite.close();
        return KT_E_FAIL;
    }

    fileToWrite.flush();
    fileToWrite.close();
    return 0;
}
//------------------------------------------------------------------
QStringList KtdAutoCodeCore::checkoutFileList(const QString&     folder_path,
                                              const QStringList& file_extensions) {
    QStringList file_list;
    QDir        dir(folder_path);
    if (!dir.exists()) {
        return file_list;
    }

    for (const QString& extension : file_extensions) {
        // 当前目录的文件列表
        QStringList file_name_list = dir.entryList(QStringList{extension}, QDir::Files, QDir::Name);
        if (file_name_list.size() > 0) {
            for (const QString& fileName : file_name_list) {
                file_list += fileName;
                qDebug() << dir.path() + QDir::separator() + fileName;
            }
        }
    }
    return file_list;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::checkoutFileList() {

    QStringList fileExtensions = {"*.csv", "*.json"};
    QStringList fileList       = checkoutFileList(parameter->CurrentFolder, fileExtensions);
    parameter->fileList        = fileList;

    qDebug() << "FileList:" << fileList;

    // 更新到目录中
    if (!parameter->RecentFolders.contains(parameter->CurrentFolder)) {
        parameter->RecentFolders.insert(0, parameter->CurrentFolder);
    }
    else {
        parameter->RecentFolders.removeOne(parameter->CurrentFolder);
        parameter->RecentFolders.insert(0, parameter->CurrentFolder);
    }

    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::copyItem(int row) {
    if (!parameter) return KT_E_POINTER;
    KT_INSIDE_LOG();

    if (row < 0 || row >= parameter->spModelMain->rowCount()) return 0;

    KtdAutoCodeModelBackend& tempList = parameter->spModelMain->getModelBackend();
    // 复制原始对象，防止move时清空
    std::unique_ptr<KtdAutoCodeItem>& item = std::make_unique<KtdAutoCodeItem>(*tempList[ row ]);
    parameter->tempItem                    = move(item);

    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::deleteItem(int row) {
    if (!parameter) return KT_E_POINTER;
    KT_INSIDE_LOG();

    KtdAutoCodeModelBackend& tempList = parameter->spModelMain->getModelBackend();

    std::vector<std::unique_ptr<KtdAutoCodeItem>> itemsSwap{};
    for (size_t i = 0; i < tempList.size(); i++) {
        std::unique_ptr<KtdAutoCodeItem>& item = tempList[ i ];
        if (i != row) {
            itemsSwap.emplace_back(move(item));
        }
    }

    parameter->spModelMain->setModelBackend(itemsSwap);

    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::exchangeData(int row1, int row2) {
    if (!parameter) return KT_E_POINTER;
    KT_INSIDE_LOG();

    KtdAutoCodeModelBackend& tempList = parameter->spModelMain->getModelBackend();

    std::vector<std::unique_ptr<KtdAutoCodeItem>> itemsSwap{};
    for (size_t i = 0; i < tempList.size(); i++) {
        size_t a = i;
        if (row1 == i) {
            a = row2;
        }
        else if (row2 == i) {
            a = row1;
        }
        std::unique_ptr<KtdAutoCodeItem>& item = tempList[ a ];
        itemsSwap.emplace_back(move(item));
    }

    parameter->spModelMain->setModelBackend(itemsSwap);

    return 0;
}
//-------------------------------------------------
KtCode KtdAutoCodeCore::folderFileTextReplace(bool isReplace) {
    if (!parameter) return KT_E_POINTER;
    if (!_codeCli) return KT_E_POINTER;
    spdlog::info(__FUNCTION__ " ({0})", isReplace);

    KtCode code = 0;
    // 设置文件夹
    _codeCli->setCurrentFolder(parameter->CurrentFolder.toLocal8Bit().constData()); // set folder

    // 设置文本控制
    bool isFolderRename = parameter->ControlReplace & 1 << 0;
    bool isFileRename   = parameter->ControlReplace & 1 << 1;
    bool isTextReplace  = parameter->ControlReplace & 1 << 2;

    // 打印多个参数
    spdlog::info("  search string is [{0}], target string is [{1}]..",
                 parameter->SearchStr.toLocal8Bit().constData(),
                 parameter->ReplaceStr.toLocal8Bit().constData());
    spdlog::info("number args are Control:{0} Folder:{1},File: {2} Text:{3}..",
                 parameter->ControlReplace, isFolderRename, isFileRename, isTextReplace);

    _codeCli->setTextControl(isFileRename, isTextReplace, isFolderRename); // set text control

    // replace file
    code = _codeCli->folder_text_replace(parameter->SearchStr.toLocal8Bit().constData(),
                                         parameter->ReplaceStr.toLocal8Bit().constData(), true);

    spdlog::info("   Finished. code = {0}.", code);
    return code;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::insert(int row) {
    if (!parameter) return KT_E_POINTER;
    KT_INSIDE_LOG();

    KtdAutoCodeModelBackend& tempList = parameter->spModelMain->getModelBackend();

    std::vector<std::unique_ptr<KtdAutoCodeItem>> itemsSwap{};
    if (parameter->spModelMain->rowCount() == 0) {
        std::unique_ptr<KtdAutoCodeItem> item = std::make_unique<KtdAutoCodeItem>();
        item->ID                              = 1;
        itemsSwap.emplace_back(move(item));
        parameter->selectedRow--;
    }
    for (size_t i = 0; i < tempList.size(); i++) {
        std::unique_ptr<KtdAutoCodeItem>& item = tempList[ i ];
        itemsSwap.emplace_back(move(item));
        if (i == row) {
            std::unique_ptr<KtdAutoCodeItem> item = std::make_unique<KtdAutoCodeItem>();
            item->ID                              = int(i + 2);
            itemsSwap.emplace_back(move(item));
        }
    }

    parameter->spModelMain->setModelBackend(itemsSwap);

    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::pasteItem(int row) {
    if (!parameter) return KT_E_POINTER;
    KT_INSIDE_LOG();

    if (row < 0 || row >= parameter->spModelMain->rowCount()) return 0;

    KtdAutoCodeModelBackend& tempList = parameter->spModelMain->getModelBackend();

    if (parameter->tempItem == nullptr) return 0;
    // 复制原始对象，防止move时清空
    std::unique_ptr<KtdAutoCodeItem>& item =
        std::make_unique<KtdAutoCodeItem>(*parameter->tempItem);
    tempList[ row ] = move(item);

    parameter->spModelMain->updateModel();
    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::pretreat() {
    KT_INSIDE_LOG();
    _pretreat = 1001;
    if (NULL == parameter) {
        return _pretreat;
    }
    _pretreat = 1002; // unfinished
    return _pretreat;
}
//------------------------------------------------
const char* KtdAutoCodeCore::process_message() const {
    if (!_codeCli) return nullptr;
    return _codeCli->message_get();
}
//------------------------------------------------
void KtdAutoCodeCore::start(const std::unique_ptr<KtdAutoCodeItem>& lch, KtinError* err) {
    // KT_INSIDE_LOG();
    // TODO start
}
//------------------------------------------------
KtCode KtdAutoCodeCore::searchStr(const QString& searchPath, const QString& searchString) {
    QDir          dir(searchPath);
    QFileInfoList entries = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllDirs | QDir::Files);

    for (const QFileInfo& entry : entries) {
        if (entry.isFile()) { // 文件

            // 检查文件名
            if ((parameter->ControlReplace & (1 << 1)) == (1 << 1)) {
                if (entry.fileName().contains(searchString)) {
                    parameter->stringOutputFile = parameter->stringOutputFile + ":..Find. File==>" +
                                                  entry.absoluteFilePath() + "\n";
                    parameter->fileCount++;
                }
            }

            // 检查文件内容
            if ((parameter->ControlReplace & (1 << 2)) == (1 << 2)) {
                parameter->textCount = 0; // 每个文件均重置
                QFile file(entry.absoluteFilePath());
                if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    QTextStream in(&file);
                    while (!in.atEnd()) {
                        QString line = in.readLine();
                        if (line.contains(searchString)) {
                            parameter->textCount++;
                            // break;
                        }
                    }
                    file.close();
                }
                parameter->textCounts = parameter->textCounts + parameter->textCount;
                if (parameter->textCount != 0) {
                    parameter->stringOutputText =
                        parameter->stringOutputText + QString::number(parameter->textCount) +
                        " matches found in the file==>" + entry.absoluteFilePath() + "\n";
                }
            }
        }
        else if (entry.isDir()) { // 文件夹
            if ((parameter->ControlReplace & (1 << 0)) == (1 << 0)) {
                if (entry.fileName().contains(searchString)) {
                    parameter->stringOutputFolder = parameter->stringOutputFolder +
                                                    ":..Find. Folder==>" +
                                                    entry.absoluteFilePath() + "\n";
                    parameter->folderCount++;
                }
            }
            // 递归遍历子目录
            searchStr(entry.absoluteFilePath(), searchString);
        }
    }

    return 0;
}
//------------------------------------------------
KtCode KtdAutoCodeCore::sort() {
    if (!parameter) return KT_E_POINTER;
    KT_INSIDE_LOG();

    KtdAutoCodeModelBackend& tempList = parameter->spModelMain->getModelBackend();
    std::vector<std::unique_ptr<KtdAutoCodeItem>> itemsSwap{};
    // 组别group由前缀NameSuffix和序号ID范围(ID/100)决定,只要一个有区别，就判定为不同组别
    int     oldID    = tempList[ 0 ]->ID;
    int     oldGroup = oldID / 100;
    QString oldNameSuffix;
    // 初始化oldNameSuffix，如果为空，设置为Unknown
    if (tempList[ 0 ]->NameSuffix != "") {
        oldNameSuffix = tempList[ 0 ]->NameSuffix;
    }
    else {
        oldNameSuffix = "Unknown";
    }

    std::unique_ptr<KtdAutoCodeItem>& item = tempList[ 0 ];
    // 检查前缀，如果为空，设置为Unknown
    if (item->NameSuffix == "") {
        item->NameSuffix = "Unknown";
    }
    itemsSwap.emplace_back(move(item));

    for (size_t i = 1; i < tempList.size(); i++) {
        std::unique_ptr<KtdAutoCodeItem>& item = tempList[ i ];
        // 检查前缀，如果为空，设置为前一个
        if (item->NameSuffix == "") {
            item->NameSuffix = oldNameSuffix;
        }
        // 如果不相等，判定为组别发生变化，则重新初始化oldNameSuffix，设置为重新排序(该行不排序)
        else if (item->NameSuffix != oldNameSuffix) {
            oldNameSuffix = item->NameSuffix;
            oldGroup      = -1;
        }
        else {
        }

        // 检查ID，≤0时设置为重新排序(该行不排序)
        if (item->ID <= 0) {
            oldGroup = -1;
            itemsSwap.emplace_back(move(item));
            continue;
        }

        // 因为ID≤0时不排序，即使这里ID>0，如果oldGroup被设置为-1，那么也不满足条件，为重新排序(该行不排序)
        if (oldGroup == item->ID / 100) {
            item->ID = oldID + 1;
            oldID++;
        }
        else {
            oldGroup = item->ID / 100;
            oldID    = item->ID;
        }
        itemsSwap.emplace_back(move(item));
    }

    parameter->spModelMain->setModelBackend(itemsSwap);

    return 0;
}
