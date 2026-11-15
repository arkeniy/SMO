#include "mainwindow.h"
#include "Exceptions.h"

#include <iostream>
#include <QHBoxLayout>
#include <QString>
#include <QFormLayout>
#include <QTextStream>
#include <QFileDialog>

namespace {
    QString priorityText(const PriorityBase* p) {
        return QString::fromUtf8(p->name());
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
m_requestId(1),
m_currentTime(0.0),
m_processedCount(0),
m_takenCount(0),
m_channelCount(0),
m_rejectedCount(0),
m_maxQueueValue(0),
m_nextArrivalTime(0.0),
m_minArrivalValue(0.0), m_maxArrivalValue(0.0),
m_minServiceValue(0.0),m_maxServiceValue(0.0),
m_gen(std::random_device{}()),
m_totalWaitTime(0.0),
m_exponential(false)
{
    m_startButton = new QPushButton("Старт симуляции", this);
    m_stopButton = new QPushButton("Остановка симуляции", this);
    m_minArrival = new QDoubleSpinBox(this);
    m_maxArrival = new QDoubleSpinBox(this);
    m_maxService = new QDoubleSpinBox(this);
    m_minService = new QDoubleSpinBox(this);
    m_channelBox = new QSpinBox(this);
    m_maxQueueBox = new QSpinBox(this);
    m_lawBox = new QComboBox(this);
    m_lawBox->addItem("Равномерный");
    m_lawBox->addItem("Экспоненциальный");
    m_saveButton = new QPushButton("Сохранить конфигурацию", this);
    m_loadButton = new QPushButton("Загрузить конфигурацию",this);

    m_minArrival ->setRange(0.1,60.0);
    m_minArrival ->setValue(1.0);
    m_maxArrival ->setRange(0.1,60.0);
    m_maxArrival ->setValue(3.0);
    m_minService ->setRange(0.1,60.0);
    m_minService ->setValue(1.0);
    m_maxService ->setRange(0.1,60.0);
    m_maxService ->setValue(4.0);
    m_channelBox ->setRange(1,60);
    m_channelBox ->setValue(1);
    m_maxQueueBox ->setRange(1,20);
    m_maxQueueBox ->setValue(5);

    m_statusLabel = new QLabel("Статус: ожидание запуска",this);
    m_timer = new QTimer(this);
    m_logFile = new QFile("simulation_log.txt",this);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    QFormLayout *paramsLayout = new QFormLayout();
    paramsLayout ->addRow("Число каналов", m_channelBox);
    paramsLayout ->addRow("Ёмкость очереди", m_maxQueueBox);
    paramsLayout ->addRow("Мин. интервал прихода", m_minArrival);
    paramsLayout ->addRow("Макс. интервал прихода", m_maxArrival);
    paramsLayout ->addRow("Закон прихода",m_lawBox);
    paramsLayout ->addRow("Мин. интервал обслуживания", m_minService);
    paramsLayout ->addRow("Макс. интервал обслуживания", m_maxService);

    mainLayout->addLayout(paramsLayout);
    mainLayout->addWidget(m_saveButton);
    mainLayout->addWidget(m_loadButton);
    mainLayout->addWidget(m_startButton);
    mainLayout->addWidget(m_stopButton);
    mainLayout->addWidget(m_statusLabel);
    setCentralWidget(centralWidget);

    connect(m_startButton, &QPushButton::clicked,this,&MainWindow::onStartClicked);
    connect(m_stopButton, &QPushButton::clicked,this,&MainWindow::onStopClicked);
    connect(m_timer, &QTimer::timeout,this,&MainWindow::onTimerStep);
    connect(m_saveButton, &QPushButton::clicked,this,&MainWindow::onSaveClicked);
    connect(m_loadButton, &QPushButton::clicked,this,&MainWindow::onLoadClicked);
}

MainWindow::~MainWindow(){}

void MainWindow::validateParameters() const {
    if (m_minArrival->value() > m_maxArrival->value()) {
        throw ParamException("Мин. интервал прихода больше максимального");
    }
    if (m_minService->value() > m_maxService->value()) {
        throw ParamException("Мин. интервал обслуживания больше максимального");
    }
}

double MainWindow::nextArrivalInterval() {
    double mean = (m_minArrivalValue + m_maxArrivalValue) / 2.0;
    if (m_exponential) {
     std::exponential_distribution<double> dist(1.0 / mean);
        return dist(m_gen);
    }
    std::uniform_real_distribution<double> dist(m_minArrivalValue, m_maxArrivalValue);
    return dist(m_gen);
}

void MainWindow::onStartClicked() {
    try {
        validateParameters();
    } catch (const ParamException& e) {
        m_statusLabel->setText(QString("Ошибка: ") + QString::fromUtf8(e.what()));
        return;
    }
    m_processedCount = 0;
    m_takenCount = 0;
    m_totalWaitTime = 0.0;
    m_rejectedCount = 0;
    m_queue.clear();
    m_channelCount = m_channelBox ->value();
    m_channels.assign(m_channelCount,ServiceChannel());

    m_minArrivalValue = m_minArrival->value();
    m_maxArrivalValue = m_maxArrival->value();
    m_minServiceValue = m_minService->value();
    m_maxServiceValue = m_maxService->value();
    m_maxQueueValue = m_maxQueueBox->value();

    m_exponential = (m_lawBox->currentIndex() == 1);

    m_currentTime = 0;
    m_requestId = 1;

    double interval = nextArrivalInterval();
    m_nextArrivalTime = m_currentTime + interval;

    if (m_logFile -> isOpen()) {
        m_logFile -> close();
    }
    m_logFile -> open(QIODevice::WriteOnly | QIODevice::Truncate);
    QTextStream out(m_logFile);
    out << "---Старт симуляции---\n";
    out << "Интервал прихода: " << m_minArrivalValue << " - " << m_maxArrivalValue << " c\n";
    out << "Закон прихода: " << m_lawBox->currentText() << "\n";
    out << "Интервал обслуживания: " << m_minServiceValue << " - " << m_maxServiceValue << " с\n";
    out << "Ёмкость очереди: " << m_maxQueueValue << " заявок\n";
    m_timer->start(1000);
}
void MainWindow::onStopClicked() {
    m_timer->stop();
    m_statusLabel->setText("Статус: симуляция остановлена");

    if (m_logFile -> isOpen()) {
        QTextStream out(m_logFile);
        out << "---Симуляция остановлена---\n";
    }
}

void MainWindow::onSaveClicked() {
    QString fileName = QFileDialog::getSaveFileName(
        this, "Сохранить конфигурацию","config.txt", "Текст(*.txt);;Все файлы (*)");
    if (fileName.isEmpty()) {
        return;
    }
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }
    QTextStream out(&file);
    out << "channels=" << m_channelBox->value() << "\n";
    out << "capacity=" << m_maxQueueBox->value() << "\n";
    out << "minArrival=" << m_minArrival->value() << "\n";
    out << "maxArrival=" << m_maxArrival->value() << "\n";
    out << "minService=" << m_minService->value() << "\n";
    out << "maxService=" << m_maxService->value() << "\n";
    out << "law=" << m_lawBox->currentIndex() << "\n";
}

void MainWindow::onLoadClicked() {
    QString fileName = QFileDialog::getOpenFileName(
        this,"Загрузить конфигурацию", "config.txt","Текст (*txt);;Все файлы (*)");
    if (fileName.isEmpty()) {
        return;
    }
    try {
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            throw ConfigException("Не удалось открыть файл");
        }
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine().trimmed();
            if (line.isEmpty()) {
                continue;
            }
            QStringList parts = line.split("=");
            if (parts.size() != 2) {
                throw ConfigException("Некорректная строка конфигурации");
            }
            QString key = parts[0].trimmed();
            QString value = parts[1].trimmed();
            bool ok = false;
            if (key == "channels"){
                m_channelBox->setValue(value.toInt(&ok));
            }
            else if (key == "capacity") {
                m_maxQueueBox->setValue(value.toInt(&ok));
            } else if (key == "minArrival") {
                m_minArrival->setValue(value.toDouble(&ok));
            } else if (key == "maxArrival") {
                m_maxArrival->setValue(value.toDouble(&ok));
            } else if (key == "minService") {
                m_minService->setValue(value.toDouble(&ok));
            } else if (key == "maxService") {
                m_maxService->setValue(value.toDouble(&ok));
            } else if (key == "law") {
                m_lawBox->setCurrentIndex(value.toInt(&ok));
            }
            if (!ok) {
                throw ConfigException("Неккоректное значение в конфигурации");
            }
        }
        if (m_minArrival->value() > m_maxArrival->value()) {
            throw ConfigException("Мин. интервал прихода больше максимального");
        }
        if (m_minService->value() > m_maxService->value()) {
            throw ConfigException("Мин. интервал обслуживания больше максимального");
        }
        m_statusLabel->setText("Конфигурация загружена");
    }catch (const ConfigException& e) {
        m_statusLabel->setText(QString("Ошибка: ") + QString::fromUtf8(e.what()));
    }
}

void MainWindow::onTimerStep() {
    m_currentTime += 1.0;

    for (ServiceChannel &ch : m_channels) {
        if (ch.update(m_currentTime)) {
            m_processedCount++;
        }
    }


    if (m_currentTime >= m_nextArrivalTime) {
        std::uniform_real_distribution<double> distPrio(0.0, 1.0);
        double u = distPrio(m_gen);

        Request::Priority priority;
        if (u < 0.10) {
            priority = Request::Priority::High;
        } else if (u < 0.40) {
            priority = Request::Priority::Medium;
        } else {
            priority = Request::Priority::Low;
        }

        if (static_cast<int>(m_queue.getSize()) < m_maxQueueValue) {
            Request req(m_requestId++,m_currentTime,priority);
            m_queue.push(req);

        if (m_logFile -> isOpen()) {
            QTextStream out(m_logFile);
            out << "Поступила заявка №" << req.getId()
            << " (" << priorityText(req.getPriority()) << ")\n";
        }
        }else {
            m_rejectedCount++;
        }

        double interval = nextArrivalInterval();
        m_nextArrivalTime = m_currentTime + interval;
    }

    try {
        if (!m_queue.isEmpty()) {
            int freeChannel = -1;//пока никого нет

            for (int i = 0; i < static_cast<int>(m_channels.size()); i++) {
                if (!m_channels[i].isBusy()) {
                    freeChannel = i;
                    break;
                }
            }
            if (freeChannel != -1) {
                Request req = m_queue.front();
                m_queue.pop();

                double wait = m_currentTime - req.getArrivalTime();
                m_totalWaitTime += wait;
                m_takenCount++;

                std::uniform_real_distribution<double> dist(m_minServiceValue, m_maxServiceValue);
                double duration = dist(m_gen);
                m_channels[freeChannel].takeRequest(req, m_currentTime,duration);
                if (m_logFile->isOpen()) {
                    QTextStream out(m_logFile);
                    out << "Взята заявка №" << req.getId()
                    << " (" << priorityText(req.getPriority()) << ")\n";
                }
            }
        }
    } catch (const QueueException& e) {//страховка
        m_statusLabel->setText(QString("Ошибка: ") + QString::fromUtf8(e.what()));
        m_timer->stop();
        return;
    }

    int busy = 0;
    for (ServiceChannel &ch : m_channels) {
        if (ch.isBusy()) {
            busy++;
        }
    }

    double avgWait = (m_takenCount > 0) ? (m_totalWaitTime / m_takenCount) : 0.0;
    QString statusText = "Время: " + QString::number(m_currentTime) + " c | " +
     "Очередь: " + QString::number(m_queue.getSize()) + " из " + QString::number(m_maxQueueValue) + " | " +
     "Занято: " + QString::number(busy) + " из " + QString::number(m_channelCount) + " | " +
     "Обслужено: " + QString::number(m_processedCount) + " | " +
     "Отказов: " + QString::number(m_rejectedCount) + " | " +
     "Ср. ожидание: " + QString::number(avgWait, 'f', 2) + " c";
    m_statusLabel->setText(statusText);
    if (m_logFile->isOpen()) {
        QTextStream out(m_logFile);
        out << statusText << "\n";
    }

}
