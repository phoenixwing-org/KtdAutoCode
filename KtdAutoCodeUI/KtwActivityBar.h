/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtwActivityBar.h
 * @version		V1.0
 * @brief		Ktw Activity Bar
 */
#ifndef KtwActivityBar_H
#define KtwActivityBar_H

// Qt
#include <QFrame>

/**
 * @brief Ktw Activity Bar
 */
class KtwActivityBar : public QFrame {
    Q_OBJECT;

public:
    /**
     * @brief set Action IID
     *
     * @param parent parent Widget
     * @param view parent view
     */
    explicit KtwActivityBar(QWidget* parent);
    virtual ~KtwActivityBar(); // @nodoc

signals:
    /**
     * @brief emit action signal
     * @param iid action iid
     * @param value extend value
     * @return int
     */
    int sendAction(const QString& iid, const QString& value = "");

    /**
     * @brief signal for primarySideBar hide
     *
     */
    void sendPrimarySideBarHide(bool state, QString iid);

public:
    /**
     * @brief initial by action list
     * @param iid toolbar iid
     */
    KtCode build(const char* iid);
};

#endif
