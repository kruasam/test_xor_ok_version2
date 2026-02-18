#ifndef CONTROLS_H
#define CONTROLS_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QRadioButton>
#include <QTimer>
#include <QProgressBar>
#include <QLabel>
#include <QThread>

#include "fileworker.h"

class Controls : public QWidget
{
    Q_OBJECT

public:
    explicit Controls(QWidget *parent = nullptr);
    ~Controls();

private slots:
    void startProcess();
    void stopProcess();
    void workerFinished();

private:
    bool parseXorValue(quint64 &value);

    QLineEdit *m_inputPath;
    QLineEdit *m_mask;
    QLineEdit *m_outputPath;
    QLineEdit *m_timerInterval;
    QLineEdit *m_xorValue;

    QCheckBox *m_deleteInput;

    QRadioButton *m_overwrite;
    QRadioButton *m_addCounter;

    QRadioButton *m_singleRun;
    QRadioButton *m_timerRun;

    QRadioButton *m_bin;
    QRadioButton *m_dec;
    QRadioButton *m_hex;

    QPushButton *m_start;
    QPushButton *m_stop;

    QProgressBar *m_progress;
    QLabel *m_status;

    QThread *m_thread;
    FileWorker *m_worker;
};

#endif
