/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.13
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QHBoxLayout *controlLayout;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *pauseButton;
    QPushButton *addProductButton;
    QSpacerItem *horizontalSpacer;
    QPushButton *saveStateButton;
    QPushButton *loadStateButton;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *scrollLayout;
    QGroupBox *animationGroupBox;
    QVBoxLayout *animationLayout;
    QWidget *animationWidget;
    QHBoxLayout *mainContentLayout;
    QGroupBox *stationsGroupBox;
    QVBoxLayout *stationsLayout;
    QGridLayout *station1Grid;
    QLabel *station1_icon;
    QLabel *station1_nameLabel;
    QLabel *station1_statusLabel;
    QProgressBar *station1_progressBar;
    QFrame *line1;
    QGridLayout *station2Grid;
    QLabel *station2_icon;
    QLabel *station2_nameLabel;
    QLabel *station2_statusLabel;
    QProgressBar *station2_progressBar;
    QFrame *line2;
    QGridLayout *station3Grid;
    QLabel *station3_icon;
    QLabel *station3_nameLabel;
    QLabel *station3_statusLabel;
    QProgressBar *station3_progressBar;
    QFrame *line3;
    QGridLayout *station4Grid;
    QLabel *station4_icon;
    QLabel *station4_nameLabel;
    QLabel *station4_statusLabel;
    QProgressBar *station4_progressBar;
    QFrame *line4;
    QGridLayout *station5Grid;
    QLabel *station5_icon;
    QLabel *station5_nameLabel;
    QLabel *station5_statusLabel;
    QProgressBar *station5_progressBar;
    QVBoxLayout *rightColumnLayout;
    QGroupBox *buffersGroupBox;
    QVBoxLayout *buffersMainLayout;
    QGridLayout *buffersGridLayout;
    QLabel *buffer1_nameLabel;
    QLabel *buffer1_countLabel;
    QProgressBar *buffer1_progressBar;
    QLabel *buffer2_nameLabel;
    QLabel *buffer2_countLabel;
    QProgressBar *buffer2_progressBar;
    QLabel *buffer3_nameLabel;
    QLabel *buffer3_countLabel;
    QProgressBar *buffer3_progressBar;
    QLabel *buffer4_nameLabel;
    QLabel *buffer4_countLabel;
    QProgressBar *buffer4_progressBar;
    QLabel *buffer5_nameLabel;
    QLabel *buffer5_countLabel;
    QProgressBar *buffer5_progressBar;
    QLabel *buffer6_nameLabel;
    QLabel *buffer6_countLabel;
    QProgressBar *buffer6_progressBar;
    QGroupBox *threadGroupBox;
    QVBoxLayout *threadBoxLayout;
    QLabel *threadsLabel;
    QGroupBox *statsGroupBox;
    QGridLayout *statsGridLayout;
    QLabel *totalProductsIcon;
    QLabel *totalProductsTextLabel;
    QLabel *totalProductsLabel;
    QLabel *bufferOpsIcon;
    QLabel *bufferOpsTextLabel;
    QLabel *bufferOpsLabel;
    QLabel *stationStatsLabel;
    QGroupBox *logGroupBox;
    QVBoxLayout *logLayout;
    QTextEdit *logTextEdit;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1600, 950);
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #f5f5f5;\n"
"}\n"
"\n"
"QGroupBox {\n"
"    font-weight: bold;\n"
"    border: 2px solid #4CAF50;\n"
"    border-radius: 8px;\n"
"    margin-top: 12px;\n"
"    padding-top: 12px;\n"
"    background-color: white;\n"
"}\n"
"\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    left: 15px;\n"
"    padding: 0 8px;\n"
"    color: #2E7D32;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"QPushButton {\n"
"    background-color: #4CAF50;\n"
"    color: white;\n"
"    border: none;\n"
"    padding: 10px 20px;\n"
"    border-radius: 6px;\n"
"    font-weight: bold;\n"
"    font-size: 11px;\n"
"    min-height: 38px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #45a049;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #3d8b40;\n"
"}\n"
"\n"
"QPushButton:disabled {\n"
"    background-color: #cccccc;\n"
"    color: #666666;\n"
"}\n"
"\n"
"#stopButton {\n"
"    background-color: #f44336;\n"
"}\n"
"\n"
"#stopButton:hover {\n"
"    background-color: #da19"
                        "0b;\n"
"}\n"
"\n"
"#pauseButton {\n"
"    background-color: #FF9800;\n"
"}\n"
"\n"
"#pauseButton:hover {\n"
"    background-color: #e68900;\n"
"}\n"
"\n"
"#addProductButton {\n"
"    background-color: #2196F3;\n"
"}\n"
"\n"
"#addProductButton:hover {\n"
"    background-color: #0b7dda;\n"
"}\n"
"\n"
"QProgressBar {\n"
"    border: 2px solid #e0e0e0;\n"
"    border-radius: 6px;\n"
"    text-align: center;\n"
"    height: 28px;\n"
"    background-color: #fafafa;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QProgressBar::chunk {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,\n"
"                                stop:0 #4CAF50, stop:1 #66BB6A);\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QTextEdit {\n"
"    border: 2px solid #e0e0e0;\n"
"    border-radius: 6px;\n"
"    background-color: #263238;\n"
"    color: #00ff00;\n"
"    font-family: \"Courier New\", monospace;\n"
"    font-size: 10pt;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QLabel {\n"
"    color: #424242;\n"
"}\n"
"\n"
"#titleLabel {\n"
"    color: #1B"
                        "5E20;\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,\n"
"                                stop:0 #C8E6C9, stop:1 #E8F5E9);\n"
"    padding: 18px;\n"
"    border-radius: 10px;\n"
"    font-size: 20px;\n"
"}\n"
"\n"
"#animationWidget {\n"
"    background-color: #E3F2FD;\n"
"    border: 3px solid #1976D2;\n"
"    border-radius: 10px;\n"
"}\n"
"\n"
"QScrollArea {\n"
"    border: none;\n"
"    background-color: transparent;\n"
"}\n"
"\n"
"QScrollBar:vertical {\n"
"    border: none;\n"
"    background: #f0f0f0;\n"
"    width: 12px;\n"
"    border-radius: 6px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical {\n"
"    background: #4CAF50;\n"
"    border-radius: 6px;\n"
"    min-height: 20px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical:hover {\n"
"    background: #45a049;\n"
"}\n"
"\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {\n"
"    border: none;\n"
"    background: none;\n"
"}\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setSpacing(12);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(15, 15, 15, 15);
        titleLabel = new QLabel(centralwidget);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setAlignment(Qt::AlignCenter);
        QFont font;
        font.setPointSize(20);
        font.setBold(true);
        font.setWeight(75);
        titleLabel->setFont(font);

        mainLayout->addWidget(titleLabel);

        controlLayout = new QHBoxLayout();
        controlLayout->setSpacing(12);
        controlLayout->setObjectName(QString::fromUtf8("controlLayout"));
        startButton = new QPushButton(centralwidget);
        startButton->setObjectName(QString::fromUtf8("startButton"));
        QIcon icon(QIcon::fromTheme(QString::fromUtf8("media-playback-start")));
        startButton->setIcon(icon);

        controlLayout->addWidget(startButton);

        stopButton = new QPushButton(centralwidget);
        stopButton->setObjectName(QString::fromUtf8("stopButton"));
        QIcon icon1(QIcon::fromTheme(QString::fromUtf8("media-playback-stop")));
        stopButton->setIcon(icon1);

        controlLayout->addWidget(stopButton);

        pauseButton = new QPushButton(centralwidget);
        pauseButton->setObjectName(QString::fromUtf8("pauseButton"));
        QIcon icon2(QIcon::fromTheme(QString::fromUtf8("media-playback-pause")));
        pauseButton->setIcon(icon2);

        controlLayout->addWidget(pauseButton);

        addProductButton = new QPushButton(centralwidget);
        addProductButton->setObjectName(QString::fromUtf8("addProductButton"));
        QIcon icon3(QIcon::fromTheme(QString::fromUtf8("list-add")));
        addProductButton->setIcon(icon3);

        controlLayout->addWidget(addProductButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        controlLayout->addItem(horizontalSpacer);

        saveStateButton = new QPushButton(centralwidget);
        saveStateButton->setObjectName(QString::fromUtf8("saveStateButton"));
        QIcon icon4(QIcon::fromTheme(QString::fromUtf8("document-save")));
        saveStateButton->setIcon(icon4);

        controlLayout->addWidget(saveStateButton);

        loadStateButton = new QPushButton(centralwidget);
        loadStateButton->setObjectName(QString::fromUtf8("loadStateButton"));
        QIcon icon5(QIcon::fromTheme(QString::fromUtf8("document-open")));
        loadStateButton->setIcon(icon5);

        controlLayout->addWidget(loadStateButton);


        mainLayout->addLayout(controlLayout);

        scrollArea = new QScrollArea(centralwidget);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 1568, 820));
        scrollLayout = new QVBoxLayout(scrollAreaWidgetContents);
        scrollLayout->setSpacing(12);
        scrollLayout->setObjectName(QString::fromUtf8("scrollLayout"));
        animationGroupBox = new QGroupBox(scrollAreaWidgetContents);
        animationGroupBox->setObjectName(QString::fromUtf8("animationGroupBox"));
        animationGroupBox->setMinimumHeight(320);
        animationLayout = new QVBoxLayout(animationGroupBox);
        animationLayout->setObjectName(QString::fromUtf8("animationLayout"));
        animationWidget = new QWidget(animationGroupBox);
        animationWidget->setObjectName(QString::fromUtf8("animationWidget"));
        animationWidget->setMinimumSize(QSize(0, 280));

        animationLayout->addWidget(animationWidget);


        scrollLayout->addWidget(animationGroupBox);

        mainContentLayout = new QHBoxLayout();
        mainContentLayout->setSpacing(12);
        mainContentLayout->setObjectName(QString::fromUtf8("mainContentLayout"));
        stationsGroupBox = new QGroupBox(scrollAreaWidgetContents);
        stationsGroupBox->setObjectName(QString::fromUtf8("stationsGroupBox"));
        stationsGroupBox->setMinimumWidth(620);
        stationsLayout = new QVBoxLayout(stationsGroupBox);
        stationsLayout->setObjectName(QString::fromUtf8("stationsLayout"));
        station1Grid = new QGridLayout();
        station1Grid->setObjectName(QString::fromUtf8("station1Grid"));
        station1Grid->setHorizontalSpacing(10);
        station1Grid->setVerticalSpacing(8);
        station1_icon = new QLabel(stationsGroupBox);
        station1_icon->setObjectName(QString::fromUtf8("station1_icon"));
        QFont font1;
        font1.setPointSize(24);
        station1_icon->setFont(font1);
        station1_icon->setAlignment(Qt::AlignCenter);

        station1Grid->addWidget(station1_icon, 0, 0, 1, 1);

        station1_nameLabel = new QLabel(stationsGroupBox);
        station1_nameLabel->setObjectName(QString::fromUtf8("station1_nameLabel"));
        QFont font2;
        font2.setPointSize(12);
        font2.setBold(true);
        font2.setWeight(75);
        station1_nameLabel->setFont(font2);

        station1Grid->addWidget(station1_nameLabel, 0, 1, 1, 1);

        station1_statusLabel = new QLabel(stationsGroupBox);
        station1_statusLabel->setObjectName(QString::fromUtf8("station1_statusLabel"));
        QFont font3;
        font3.setPointSize(10);
        station1_statusLabel->setFont(font3);

        station1Grid->addWidget(station1_statusLabel, 1, 1, 1, 1);

        station1_progressBar = new QProgressBar(stationsGroupBox);
        station1_progressBar->setObjectName(QString::fromUtf8("station1_progressBar"));
        station1_progressBar->setValue(0);

        station1Grid->addWidget(station1_progressBar, 2, 0, 1, 2);


        stationsLayout->addLayout(station1Grid);

        line1 = new QFrame(stationsGroupBox);
        line1->setObjectName(QString::fromUtf8("line1"));
        line1->setFrameShape(QFrame::HLine);
        line1->setFrameShadow(QFrame::Sunken);

        stationsLayout->addWidget(line1);

        station2Grid = new QGridLayout();
        station2Grid->setObjectName(QString::fromUtf8("station2Grid"));
        station2Grid->setHorizontalSpacing(10);
        station2Grid->setVerticalSpacing(8);
        station2_icon = new QLabel(stationsGroupBox);
        station2_icon->setObjectName(QString::fromUtf8("station2_icon"));
        station2_icon->setFont(font1);
        station2_icon->setAlignment(Qt::AlignCenter);

        station2Grid->addWidget(station2_icon, 0, 0, 1, 1);

        station2_nameLabel = new QLabel(stationsGroupBox);
        station2_nameLabel->setObjectName(QString::fromUtf8("station2_nameLabel"));
        station2_nameLabel->setFont(font2);

        station2Grid->addWidget(station2_nameLabel, 0, 1, 1, 1);

        station2_statusLabel = new QLabel(stationsGroupBox);
        station2_statusLabel->setObjectName(QString::fromUtf8("station2_statusLabel"));
        station2_statusLabel->setFont(font3);

        station2Grid->addWidget(station2_statusLabel, 1, 1, 1, 1);

        station2_progressBar = new QProgressBar(stationsGroupBox);
        station2_progressBar->setObjectName(QString::fromUtf8("station2_progressBar"));
        station2_progressBar->setValue(0);

        station2Grid->addWidget(station2_progressBar, 2, 0, 1, 2);


        stationsLayout->addLayout(station2Grid);

        line2 = new QFrame(stationsGroupBox);
        line2->setObjectName(QString::fromUtf8("line2"));
        line2->setFrameShape(QFrame::HLine);
        line2->setFrameShadow(QFrame::Sunken);

        stationsLayout->addWidget(line2);

        station3Grid = new QGridLayout();
        station3Grid->setObjectName(QString::fromUtf8("station3Grid"));
        station3Grid->setHorizontalSpacing(10);
        station3Grid->setVerticalSpacing(8);
        station3_icon = new QLabel(stationsGroupBox);
        station3_icon->setObjectName(QString::fromUtf8("station3_icon"));
        station3_icon->setFont(font1);
        station3_icon->setAlignment(Qt::AlignCenter);

        station3Grid->addWidget(station3_icon, 0, 0, 1, 1);

        station3_nameLabel = new QLabel(stationsGroupBox);
        station3_nameLabel->setObjectName(QString::fromUtf8("station3_nameLabel"));
        station3_nameLabel->setFont(font2);

        station3Grid->addWidget(station3_nameLabel, 0, 1, 1, 1);

        station3_statusLabel = new QLabel(stationsGroupBox);
        station3_statusLabel->setObjectName(QString::fromUtf8("station3_statusLabel"));
        station3_statusLabel->setFont(font3);

        station3Grid->addWidget(station3_statusLabel, 1, 1, 1, 1);

        station3_progressBar = new QProgressBar(stationsGroupBox);
        station3_progressBar->setObjectName(QString::fromUtf8("station3_progressBar"));
        station3_progressBar->setValue(0);

        station3Grid->addWidget(station3_progressBar, 2, 0, 1, 2);


        stationsLayout->addLayout(station3Grid);

        line3 = new QFrame(stationsGroupBox);
        line3->setObjectName(QString::fromUtf8("line3"));
        line3->setFrameShape(QFrame::HLine);
        line3->setFrameShadow(QFrame::Sunken);

        stationsLayout->addWidget(line3);

        station4Grid = new QGridLayout();
        station4Grid->setObjectName(QString::fromUtf8("station4Grid"));
        station4Grid->setHorizontalSpacing(10);
        station4Grid->setVerticalSpacing(8);
        station4_icon = new QLabel(stationsGroupBox);
        station4_icon->setObjectName(QString::fromUtf8("station4_icon"));
        station4_icon->setFont(font1);
        station4_icon->setAlignment(Qt::AlignCenter);

        station4Grid->addWidget(station4_icon, 0, 0, 1, 1);

        station4_nameLabel = new QLabel(stationsGroupBox);
        station4_nameLabel->setObjectName(QString::fromUtf8("station4_nameLabel"));
        station4_nameLabel->setFont(font2);

        station4Grid->addWidget(station4_nameLabel, 0, 1, 1, 1);

        station4_statusLabel = new QLabel(stationsGroupBox);
        station4_statusLabel->setObjectName(QString::fromUtf8("station4_statusLabel"));
        station4_statusLabel->setFont(font3);

        station4Grid->addWidget(station4_statusLabel, 1, 1, 1, 1);

        station4_progressBar = new QProgressBar(stationsGroupBox);
        station4_progressBar->setObjectName(QString::fromUtf8("station4_progressBar"));
        station4_progressBar->setValue(0);

        station4Grid->addWidget(station4_progressBar, 2, 0, 1, 2);


        stationsLayout->addLayout(station4Grid);

        line4 = new QFrame(stationsGroupBox);
        line4->setObjectName(QString::fromUtf8("line4"));
        line4->setFrameShape(QFrame::HLine);
        line4->setFrameShadow(QFrame::Sunken);

        stationsLayout->addWidget(line4);

        station5Grid = new QGridLayout();
        station5Grid->setObjectName(QString::fromUtf8("station5Grid"));
        station5Grid->setHorizontalSpacing(10);
        station5Grid->setVerticalSpacing(8);
        station5_icon = new QLabel(stationsGroupBox);
        station5_icon->setObjectName(QString::fromUtf8("station5_icon"));
        station5_icon->setFont(font1);
        station5_icon->setAlignment(Qt::AlignCenter);

        station5Grid->addWidget(station5_icon, 0, 0, 1, 1);

        station5_nameLabel = new QLabel(stationsGroupBox);
        station5_nameLabel->setObjectName(QString::fromUtf8("station5_nameLabel"));
        station5_nameLabel->setFont(font2);

        station5Grid->addWidget(station5_nameLabel, 0, 1, 1, 1);

        station5_statusLabel = new QLabel(stationsGroupBox);
        station5_statusLabel->setObjectName(QString::fromUtf8("station5_statusLabel"));
        station5_statusLabel->setFont(font3);

        station5Grid->addWidget(station5_statusLabel, 1, 1, 1, 1);

        station5_progressBar = new QProgressBar(stationsGroupBox);
        station5_progressBar->setObjectName(QString::fromUtf8("station5_progressBar"));
        station5_progressBar->setValue(0);

        station5Grid->addWidget(station5_progressBar, 2, 0, 1, 2);


        stationsLayout->addLayout(station5Grid);


        mainContentLayout->addWidget(stationsGroupBox);

        rightColumnLayout = new QVBoxLayout();
        rightColumnLayout->setSpacing(12);
        rightColumnLayout->setObjectName(QString::fromUtf8("rightColumnLayout"));
        buffersGroupBox = new QGroupBox(scrollAreaWidgetContents);
        buffersGroupBox->setObjectName(QString::fromUtf8("buffersGroupBox"));
        buffersMainLayout = new QVBoxLayout(buffersGroupBox);
        buffersMainLayout->setObjectName(QString::fromUtf8("buffersMainLayout"));
        buffersGridLayout = new QGridLayout();
        buffersGridLayout->setObjectName(QString::fromUtf8("buffersGridLayout"));
        buffersGridLayout->setHorizontalSpacing(8);
        buffersGridLayout->setVerticalSpacing(6);
        buffer1_nameLabel = new QLabel(buffersGroupBox);
        buffer1_nameLabel->setObjectName(QString::fromUtf8("buffer1_nameLabel"));
        QFont font4;
        font4.setPointSize(10);
        font4.setBold(true);
        font4.setWeight(75);
        buffer1_nameLabel->setFont(font4);

        buffersGridLayout->addWidget(buffer1_nameLabel, 0, 0, 1, 1);

        buffer1_countLabel = new QLabel(buffersGroupBox);
        buffer1_countLabel->setObjectName(QString::fromUtf8("buffer1_countLabel"));
        buffer1_countLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        buffer1_countLabel->setFont(font3);

        buffersGridLayout->addWidget(buffer1_countLabel, 0, 1, 1, 1);

        buffer1_progressBar = new QProgressBar(buffersGroupBox);
        buffer1_progressBar->setObjectName(QString::fromUtf8("buffer1_progressBar"));
        buffer1_progressBar->setValue(0);

        buffersGridLayout->addWidget(buffer1_progressBar, 1, 0, 1, 2);

        buffer2_nameLabel = new QLabel(buffersGroupBox);
        buffer2_nameLabel->setObjectName(QString::fromUtf8("buffer2_nameLabel"));
        QFont font5;
        font5.setBold(true);
        font5.setWeight(75);
        buffer2_nameLabel->setFont(font5);

        buffersGridLayout->addWidget(buffer2_nameLabel, 2, 0, 1, 1);

        buffer2_countLabel = new QLabel(buffersGroupBox);
        buffer2_countLabel->setObjectName(QString::fromUtf8("buffer2_countLabel"));
        buffer2_countLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        buffersGridLayout->addWidget(buffer2_countLabel, 2, 1, 1, 1);

        buffer2_progressBar = new QProgressBar(buffersGroupBox);
        buffer2_progressBar->setObjectName(QString::fromUtf8("buffer2_progressBar"));
        buffer2_progressBar->setValue(0);

        buffersGridLayout->addWidget(buffer2_progressBar, 3, 0, 1, 2);

        buffer3_nameLabel = new QLabel(buffersGroupBox);
        buffer3_nameLabel->setObjectName(QString::fromUtf8("buffer3_nameLabel"));
        buffer3_nameLabel->setFont(font5);

        buffersGridLayout->addWidget(buffer3_nameLabel, 4, 0, 1, 1);

        buffer3_countLabel = new QLabel(buffersGroupBox);
        buffer3_countLabel->setObjectName(QString::fromUtf8("buffer3_countLabel"));
        buffer3_countLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        buffersGridLayout->addWidget(buffer3_countLabel, 4, 1, 1, 1);

        buffer3_progressBar = new QProgressBar(buffersGroupBox);
        buffer3_progressBar->setObjectName(QString::fromUtf8("buffer3_progressBar"));
        buffer3_progressBar->setValue(0);

        buffersGridLayout->addWidget(buffer3_progressBar, 5, 0, 1, 2);

        buffer4_nameLabel = new QLabel(buffersGroupBox);
        buffer4_nameLabel->setObjectName(QString::fromUtf8("buffer4_nameLabel"));
        buffer4_nameLabel->setFont(font5);

        buffersGridLayout->addWidget(buffer4_nameLabel, 6, 0, 1, 1);

        buffer4_countLabel = new QLabel(buffersGroupBox);
        buffer4_countLabel->setObjectName(QString::fromUtf8("buffer4_countLabel"));
        buffer4_countLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        buffersGridLayout->addWidget(buffer4_countLabel, 6, 1, 1, 1);

        buffer4_progressBar = new QProgressBar(buffersGroupBox);
        buffer4_progressBar->setObjectName(QString::fromUtf8("buffer4_progressBar"));
        buffer4_progressBar->setValue(0);

        buffersGridLayout->addWidget(buffer4_progressBar, 7, 0, 1, 2);

        buffer5_nameLabel = new QLabel(buffersGroupBox);
        buffer5_nameLabel->setObjectName(QString::fromUtf8("buffer5_nameLabel"));
        buffer5_nameLabel->setFont(font5);

        buffersGridLayout->addWidget(buffer5_nameLabel, 8, 0, 1, 1);

        buffer5_countLabel = new QLabel(buffersGroupBox);
        buffer5_countLabel->setObjectName(QString::fromUtf8("buffer5_countLabel"));
        buffer5_countLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        buffersGridLayout->addWidget(buffer5_countLabel, 8, 1, 1, 1);

        buffer5_progressBar = new QProgressBar(buffersGroupBox);
        buffer5_progressBar->setObjectName(QString::fromUtf8("buffer5_progressBar"));
        buffer5_progressBar->setValue(0);

        buffersGridLayout->addWidget(buffer5_progressBar, 9, 0, 1, 2);

        buffer6_nameLabel = new QLabel(buffersGroupBox);
        buffer6_nameLabel->setObjectName(QString::fromUtf8("buffer6_nameLabel"));
        buffer6_nameLabel->setFont(font4);

        buffersGridLayout->addWidget(buffer6_nameLabel, 10, 0, 1, 1);

        buffer6_countLabel = new QLabel(buffersGroupBox);
        buffer6_countLabel->setObjectName(QString::fromUtf8("buffer6_countLabel"));
        buffer6_countLabel->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);
        buffer6_countLabel->setFont(font3);

        buffersGridLayout->addWidget(buffer6_countLabel, 10, 1, 1, 1);

        buffer6_progressBar = new QProgressBar(buffersGroupBox);
        buffer6_progressBar->setObjectName(QString::fromUtf8("buffer6_progressBar"));
        buffer6_progressBar->setValue(0);

        buffersGridLayout->addWidget(buffer6_progressBar, 11, 0, 1, 2);


        buffersMainLayout->addLayout(buffersGridLayout);


        rightColumnLayout->addWidget(buffersGroupBox);

        threadGroupBox = new QGroupBox(scrollAreaWidgetContents);
        threadGroupBox->setObjectName(QString::fromUtf8("threadGroupBox"));
        threadBoxLayout = new QVBoxLayout(threadGroupBox);
        threadBoxLayout->setObjectName(QString::fromUtf8("threadBoxLayout"));
        threadsLabel = new QLabel(threadGroupBox);
        threadsLabel->setObjectName(QString::fromUtf8("threadsLabel"));
        threadsLabel->setWordWrap(true);
        threadsLabel->setFont(font3);

        threadBoxLayout->addWidget(threadsLabel);


        rightColumnLayout->addWidget(threadGroupBox);


        mainContentLayout->addLayout(rightColumnLayout);


        scrollLayout->addLayout(mainContentLayout);

        statsGroupBox = new QGroupBox(scrollAreaWidgetContents);
        statsGroupBox->setObjectName(QString::fromUtf8("statsGroupBox"));
        statsGridLayout = new QGridLayout(statsGroupBox);
        statsGridLayout->setObjectName(QString::fromUtf8("statsGridLayout"));
        statsGridLayout->setHorizontalSpacing(15);
        statsGridLayout->setVerticalSpacing(10);
        totalProductsIcon = new QLabel(statsGroupBox);
        totalProductsIcon->setObjectName(QString::fromUtf8("totalProductsIcon"));
        QFont font6;
        font6.setPointSize(18);
        totalProductsIcon->setFont(font6);

        statsGridLayout->addWidget(totalProductsIcon, 0, 0, 1, 1);

        totalProductsTextLabel = new QLabel(statsGroupBox);
        totalProductsTextLabel->setObjectName(QString::fromUtf8("totalProductsTextLabel"));
        QFont font7;
        font7.setPointSize(11);
        font7.setBold(true);
        font7.setWeight(75);
        totalProductsTextLabel->setFont(font7);

        statsGridLayout->addWidget(totalProductsTextLabel, 0, 1, 1, 1);

        totalProductsLabel = new QLabel(statsGroupBox);
        totalProductsLabel->setObjectName(QString::fromUtf8("totalProductsLabel"));
        QFont font8;
        font8.setPointSize(16);
        font8.setBold(true);
        font8.setWeight(75);
        totalProductsLabel->setFont(font8);
        totalProductsLabel->setStyleSheet(QString::fromUtf8("color: #4CAF50;"));

        statsGridLayout->addWidget(totalProductsLabel, 0, 2, 1, 1);

        bufferOpsIcon = new QLabel(statsGroupBox);
        bufferOpsIcon->setObjectName(QString::fromUtf8("bufferOpsIcon"));
        bufferOpsIcon->setFont(font6);

        statsGridLayout->addWidget(bufferOpsIcon, 1, 0, 1, 1);

        bufferOpsTextLabel = new QLabel(statsGroupBox);
        bufferOpsTextLabel->setObjectName(QString::fromUtf8("bufferOpsTextLabel"));
        bufferOpsTextLabel->setFont(font7);

        statsGridLayout->addWidget(bufferOpsTextLabel, 1, 1, 1, 1);

        bufferOpsLabel = new QLabel(statsGroupBox);
        bufferOpsLabel->setObjectName(QString::fromUtf8("bufferOpsLabel"));
        bufferOpsLabel->setFont(font8);
        bufferOpsLabel->setStyleSheet(QString::fromUtf8("color: #2196F3;"));

        statsGridLayout->addWidget(bufferOpsLabel, 1, 2, 1, 1);

        stationStatsLabel = new QLabel(statsGroupBox);
        stationStatsLabel->setObjectName(QString::fromUtf8("stationStatsLabel"));
        stationStatsLabel->setWordWrap(true);
        stationStatsLabel->setFont(font3);

        statsGridLayout->addWidget(stationStatsLabel, 2, 0, 1, 3);


        scrollLayout->addWidget(statsGroupBox);

        logGroupBox = new QGroupBox(scrollAreaWidgetContents);
        logGroupBox->setObjectName(QString::fromUtf8("logGroupBox"));
        logLayout = new QVBoxLayout(logGroupBox);
        logLayout->setObjectName(QString::fromUtf8("logLayout"));
        logTextEdit = new QTextEdit(logGroupBox);
        logTextEdit->setObjectName(QString::fromUtf8("logTextEdit"));
        logTextEdit->setReadOnly(true);
        logTextEdit->setMinimumHeight(200);

        logLayout->addWidget(logTextEdit);


        scrollLayout->addWidget(logGroupBox);

        scrollArea->setWidget(scrollAreaWidgetContents);

        mainLayout->addWidget(scrollArea);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1600, 23));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Simulador de L\303\255nea de Producci\303\263n", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\217\255 SIMULADOR DE L\303\215NEA DE PRODUCCI\303\223N DE ELECTRODOM\303\211STICOS \360\237\217\255", nullptr));
        startButton->setText(QCoreApplication::translate("MainWindow", "\342\226\266 Iniciar Simulaci\303\263n", nullptr));
        stopButton->setText(QCoreApplication::translate("MainWindow", "\342\226\240 Detener Simulaci\303\263n", nullptr));
        pauseButton->setText(QCoreApplication::translate("MainWindow", "\342\217\270 Pausar", nullptr));
        addProductButton->setText(QCoreApplication::translate("MainWindow", "\342\236\225 Agregar Producto", nullptr));
        saveStateButton->setText(QCoreApplication::translate("MainWindow", "\360\237\222\276 Guardar Estado", nullptr));
        loadStateButton->setText(QCoreApplication::translate("MainWindow", "\360\237\223\202 Cargar Estado", nullptr));
        animationGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\216\254 ANIMACI\303\223N DE L\303\215NEA DE PRODUCCI\303\223N", nullptr));
        stationsGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\217\255 ESTACIONES DE TRABAJO", nullptr));
        station1_icon->setText(QCoreApplication::translate("MainWindow", "\360\237\224\247", nullptr));
        station1_nameLabel->setText(QCoreApplication::translate("MainWindow", "Estaci\303\263n 1: Ensamblaje", nullptr));
        station1_statusLabel->setText(QCoreApplication::translate("MainWindow", "Estado: Idle - 0%", nullptr));
        station2_icon->setText(QCoreApplication::translate("MainWindow", "\360\237\224\215", nullptr));
        station2_nameLabel->setText(QCoreApplication::translate("MainWindow", "Estaci\303\263n 2: Inspecci\303\263n", nullptr));
        station2_statusLabel->setText(QCoreApplication::translate("MainWindow", "Estado: Idle - 0%", nullptr));
        station3_icon->setText(QCoreApplication::translate("MainWindow", "\360\237\216\250", nullptr));
        station3_nameLabel->setText(QCoreApplication::translate("MainWindow", "Estaci\303\263n 3: Pintado", nullptr));
        station3_statusLabel->setText(QCoreApplication::translate("MainWindow", "Estado: Idle - 0%", nullptr));
        station4_icon->setText(QCoreApplication::translate("MainWindow", "\342\232\241", nullptr));
        station4_nameLabel->setText(QCoreApplication::translate("MainWindow", "Estaci\303\263n 4: Pruebas", nullptr));
        station4_statusLabel->setText(QCoreApplication::translate("MainWindow", "Estado: Idle - 0%", nullptr));
        station5_icon->setText(QCoreApplication::translate("MainWindow", "\360\237\223\246", nullptr));
        station5_nameLabel->setText(QCoreApplication::translate("MainWindow", "Estaci\303\263n 5: Empaquetado", nullptr));
        station5_statusLabel->setText(QCoreApplication::translate("MainWindow", "Estado: Idle - 0%", nullptr));
        buffersGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\223\212 BUFFERS DE COMUNICACI\303\223N", nullptr));
        buffer1_nameLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\245 Buffer 1:", nullptr));
        buffer1_countLabel->setText(QCoreApplication::translate("MainWindow", "0 / 10", nullptr));
        buffer2_nameLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\246 Buffer 2:", nullptr));
        buffer2_countLabel->setText(QCoreApplication::translate("MainWindow", "0 / 8", nullptr));
        buffer3_nameLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\246 Buffer 3:", nullptr));
        buffer3_countLabel->setText(QCoreApplication::translate("MainWindow", "0 / 8", nullptr));
        buffer4_nameLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\246 Buffer 4:", nullptr));
        buffer4_countLabel->setText(QCoreApplication::translate("MainWindow", "0 / 8", nullptr));
        buffer5_nameLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\246 Buffer 5:", nullptr));
        buffer5_countLabel->setText(QCoreApplication::translate("MainWindow", "0 / 8", nullptr));
        buffer6_nameLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\244 Buffer 6:", nullptr));
        buffer6_countLabel->setText(QCoreApplication::translate("MainWindow", "0 / 15", nullptr));
        threadGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\247\265 GESTI\303\223N DE HILOS Y PROCESOS", nullptr));
        threadsLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\224\204 Hilos activos: 0 | Lista: Ninguno", nullptr));
        statsGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\223\210 ESTAD\303\215STICAS DEL SISTEMA EN TIEMPO REAL", nullptr));
        totalProductsIcon->setText(QCoreApplication::translate("MainWindow", "\342\234\205", nullptr));
        totalProductsTextLabel->setText(QCoreApplication::translate("MainWindow", "Total Productos Procesados:", nullptr));
        totalProductsLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        bufferOpsIcon->setText(QCoreApplication::translate("MainWindow", "\360\237\224\204", nullptr));
        bufferOpsTextLabel->setText(QCoreApplication::translate("MainWindow", "Operaciones de Buffer:", nullptr));
        bufferOpsLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        stationStatsLabel->setText(QCoreApplication::translate("MainWindow", "\360\237\223\212 Estad\303\255sticas por estaci\303\263n: Esperando datos...", nullptr));
        logGroupBox->setTitle(QCoreApplication::translate("MainWindow", "\360\237\223\235 REGISTRO DE EVENTOS Y LOGS DEL SISTEMA", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
