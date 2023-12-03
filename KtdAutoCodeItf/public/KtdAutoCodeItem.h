/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     Private License
 * @author      Kuntai
 * @file        KtdAutoCodeItem.h
 * @version		V1.0
 * @brief		parameter class
 */

#ifndef KtdAutoCodeItem_H
#define KtdAutoCodeItem_H

// Qt
#include <QDate>
#include <QMap>
#include <QString>
#include <QStringList>

// Ktd
#include "KtdAutoCodeDefine.h"

typedef QMap<QString, QString> KtQStringMap;

/**
 * @brief Abstract class represent a KtdAutoCodeItem application. Is not supposed to be instantiated
 * directly.
 */
class KtdAutoCodeItem {
public:
    /** @brief Standard constructors and destructors */
    KtdAutoCodeItem();
    virtual ~KtdAutoCodeItem();

    /** @brief Copy constructor and equal operator */
    KtdAutoCodeItem(const KtdAutoCodeItem&);
    KtdAutoCodeItem& operator=(const KtdAutoCodeItem&);

public:
    /**
     * @brief cout class members for debug
     * @return void
     */
    void dump();

    /**
     * @brief Return the full command that is used for the launching
     *
     * @return QString of the command
     */
    virtual QString command() const {
        return QString();
    };

    bool isValid() const {
        return _isValid;
    };

protected:
    /**
     * @brief Indicate if this instance is valid or not
     */
    bool _isValid{false};

public:
    // START KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM DECLARATION

    // clang-format off

    // @app Kt Auto Code
    // @version 3.3.3, (2023)

    /**
     * @brief Name Suffix
     * @author Kevin
     * @date 2023-12-02
     * @id 1
     */
    QString NameSuffix;

    /**
     * @brief item id
     * @author Kevin
     * @date 2023-12-02
     * @id 2
     */
    QString ID;

    /**
     * @brief Title Note
     * @author Kevin
     * @date 2023-12-02
     * @id 3
     */
    QString Name;

    /**
     * @brief Param String
     * @author Kevin
     * @date 2023-12-02
     * @id 4
     */
    QString ParamString;

    /**
     * @brief Data Type
     * @author Kevin
     * @date 2023-12-02
     * @id 5
     */
    QString DataType;

    /**
     * @brief TC Kind
     * @author Kevin
     * @date 2023-12-02
     * @id 6
     */
    QString TCKind;

    /**
     * @brief Default Value
     * @author Kevin
     * @date 2023-12-02
     * @id 7
     */
    QString DefaultValue;

    /**
     * @brief CAT Attr In Out
     * @author Kevin
     * @date 2023-12-02
     * @id 8
     */
    QString CATAttrInOut;

    /**
     * @brief Is List
     * @author Kevin
     * @date 2023-12-02
     * @id 9
     */
    int IsList;

    /**
     * @brief Is On Tree
     * @author Kevin
     * @date 2023-12-02
     * @id 10
     */
    int IsOnTree;

    /**
     * @brief Component Type
     * @author Kevin
     * @date 2023-12-02
     * @id 11
     */
    QString Component;

    /**
     * @brief Component Count
     * @author Kevin
     * @date 2023-12-02
     * @id 12
     */
    int ComponentCount;

    /**
     * @brief Is On Param Dlg
     * @author Kevin
     * @date 2023-12-02
     * @id 13
     */
    int IsParamDlg;

    /**
     * @brief Data Unit
     * @author Kevin
     * @date 2023-12-02
     * @id 14
     */
    QString Unit;

    /**
     * @brief Author
     * @author Kevin
     * @date 2023-12-02
     * @id 15
     */
    QString Author;

    /**
     * @brief Create Date
     * @author Kevin
     * @date 2023-12-02
     * @id 16
     */
    QString CreateDate;

    /**
     * @brief Notes
     * @author Kevin
     * @date 2023-12-02
     * @id 17
     */
    QString Notes;

    // clang-format on
    // END KEVIN CAA WIZARD SECTION KtdAutoCodeItem PARAM DECLARATION
};
#endif
