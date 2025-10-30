#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "productioncontroller.h"
#include "animationmanager.h"
#include "animationscene.h"
#include "threadmanager.h"
#include "producttracker.h"
#include "logger.h"
#include "generalcleanthread.h"
#include "generallogsthread.h"
#include "generalstatsthread.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startButton_clicked();
    void on_stopButton_clicked();
    void on_pauseButton_clicked();
    void on_addProductButton_clicked();
    void on_saveStateButton_clicked();
    void on_loadStateButton_clicked();

    void updateStationStatus(int stationId, const QString &status, int progress);
    void updateBufferCount(int bufferId, int newCount);
    void appendLogMessage(const QString &message);
    void onProductProcessed(int stationId);
    void onStatsUpdated(const SystemStats &stats);
    void onThreadStatusChanged(const QString& threadName, const QString& status);
    void produceProducts();
    void updateThreadList();

private:
    void setupSimulation();
    void cleanupSimulation();
    void setupUI();
    void loadState();
    void saveState();
    void setupAnimationArea();

    Ui::MainWindow *ui;

    ProductionController *m_controller = nullptr;
    AnimationManager *m_animationManager = nullptr;
    ThreadManager *m_threadManager = nullptr;
    ProductTracker *m_productTracker = nullptr;

    GeneralCleanThread *m_cleanThread = nullptr;
    GeneralLogsThread *m_logsThread = nullptr;
    GeneralStatsThread *m_statsThread = nullptr;

    QTimer *m_productionTimer = nullptr;
    QTimer *m_threadMonitorTimer = nullptr;

    QList<Product*> m_products;
    int m_productCounter = 0;
    bool m_isPaused = false;
};

#endif // MAINWINDOW_H
