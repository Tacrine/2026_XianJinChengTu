/********************************************************************************
** Form generated from reading UI file 'interface.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_INTERFACE_H
#define UI_INTERFACE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Interface
{
public:
    QLabel *TitleDecoration_W;
    QToolButton *Close;
    QLabel *GoldLabel;
    QLabel *TotalLabel;
    QTableView *tableView;
    QPushButton *Run;

    void setupUi(QWidget *Interface)
    {
        if (Interface->objectName().isEmpty())
            Interface->setObjectName(QString::fromUtf8("Interface"));
        Interface->resize(780, 520);
        TitleDecoration_W = new QLabel(Interface);
        TitleDecoration_W->setObjectName(QString::fromUtf8("TitleDecoration_W"));
        TitleDecoration_W->setGeometry(QRect(0, 0, 778, 35));
        Close = new QToolButton(Interface);
        Close->setObjectName(QString::fromUtf8("Close"));
        Close->setGeometry(QRect(740, 11, 36, 24));
        GoldLabel = new QLabel(Interface);
        GoldLabel->setObjectName(QString::fromUtf8("GoldLabel"));
        GoldLabel->setGeometry(QRect(290, 5, 200, 20));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(GoldLabel->sizePolicy().hasHeightForWidth());
        GoldLabel->setSizePolicy(sizePolicy);
        GoldLabel->setAlignment(Qt::AlignCenter);
        TotalLabel = new QLabel(Interface);
        TotalLabel->setObjectName(QString::fromUtf8("TotalLabel"));
        TotalLabel->setGeometry(QRect(20, 45, 100, 20));
        tableView = new QTableView(Interface);
        tableView->setObjectName(QString::fromUtf8("tableView"));
        tableView->setGeometry(QRect(20, 75, 740, 380));
        Run = new QPushButton(Interface);
        Run->setObjectName(QString::fromUtf8("Run"));
        Run->setGeometry(QRect(660, 470, 100, 30));

        retranslateUi(Interface);

        QMetaObject::connectSlotsByName(Interface);
    } // setupUi

    void retranslateUi(QWidget *Interface)
    {
        Interface->setWindowTitle(QCoreApplication::translate("Interface", "Cross-Net Spacing Violations", nullptr));
        TitleDecoration_W->setText(QString());
        Close->setText(QString());
        GoldLabel->setText(QCoreApplication::translate("Interface", "Cross-Net Spacing Violations", nullptr));
        TotalLabel->setText(QCoreApplication::translate("Interface", "Total: 0", nullptr));
        Run->setText(QCoreApplication::translate("Interface", "Run", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Interface: public Ui_Interface {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_INTERFACE_H
