#ifndef SMO_MAINWINDOW_H
#define SMO_MAINWINDOW_H

#include <exception>
#include <random>
#include <vector>
#include <QSpinBox>
#include <QMainWindow>
#include <QTimer>
#include <QPushButton>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QFile>

#include "Queue.h"
#include "ServiceChannel.h"

class ParamException : public std::exception {
    public:
    ParamException(const char* message) : m_message(message) {}
    const char* what() const noexcept override {
        return m_message;
    }
    private:
    const char* m_message;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

    public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    private slots:
    void onStartClicked();
    void onStopClicked();
    void onTimerStep();

    private:
    void validateParameters() const;
    std:: mt19937 m_gen;
    QFile *m_logFile;
    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QDoubleSpinBox *m_minArrival;
    QDoubleSpinBox *m_maxArrival;
    QDoubleSpinBox *m_minService;
    QDoubleSpinBox *m_maxService;
    QLabel *m_statusLabel;
    QSpinBox *m_channelBox;
    QSpinBox *m_maxQueueBox;

    QTimer *m_timer;
    Queue m_queue;
    std::vector<ServiceChannel> m_channels;

    int m_requestId;
    int m_processedCount,
    m_takenCount;
    int m_channelCount;
    int m_maxQueueValue;
    int m_rejectedCount;
    double m_currentTime,
    m_nextArrivalTime,
    m_minArrivalValue,
    m_maxArrivalValue,
    m_minServiceValue,
    m_maxServiceValue,
    m_totalWaitTime;
};
#endif //SMO_MAINWINDOW_H