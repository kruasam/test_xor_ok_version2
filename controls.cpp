#include "controls.h"
#include <QtWidgets>
#include <QDir>

Controls::Controls(QWidget *parent)
    : QWidget(parent),
    m_thread(nullptr),
    m_worker(nullptr)
{
    QVBoxLayout *mainLayout = new QVBoxLayout;

    mainLayout->addWidget(new QLabel("Input folder path"));
    m_inputPath = new QLineEdit(QDir::currentPath());
    mainLayout->addWidget(m_inputPath);

    mainLayout->addWidget(new QLabel("File mask (example: *.txt)"));
    m_mask = new QLineEdit("*.txt");
    mainLayout->addWidget(m_mask);

    mainLayout->addWidget(new QLabel("Output folder path"));
    m_outputPath = new QLineEdit(QDir::currentPath());
    mainLayout->addWidget(m_outputPath);

    m_deleteInput = new QCheckBox("Delete input file after processing");
    mainLayout->addWidget(m_deleteInput);

    mainLayout->addWidget(new QLabel("If output file exists:"));
    m_overwrite = new QRadioButton("Overwrite");
    m_addCounter = new QRadioButton("Add counter");
    m_overwrite->setChecked(true);
    mainLayout->addWidget(m_overwrite);
    mainLayout->addWidget(m_addCounter);

    mainLayout->addWidget(new QLabel("8-byte XOR value"));
    m_xorValue = new QLineEdit;
    mainLayout->addWidget(m_xorValue);

    QGroupBox *baseGroup = new QGroupBox("Number system");
    QVBoxLayout *baseLayout = new QVBoxLayout;

    m_bin = new QRadioButton("Binary (2)");
    m_dec = new QRadioButton("Decimal (10)");
    m_hex = new QRadioButton("Hexadecimal (16)");
    m_dec->setChecked(true);

    baseLayout->addWidget(m_bin);
    baseLayout->addWidget(m_dec);
    baseLayout->addWidget(m_hex);

    baseGroup->setLayout(baseLayout);
    mainLayout->addWidget(baseGroup);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    m_start = new QPushButton("Start");
    m_stop = new QPushButton("Stop");
    btnLayout->addWidget(m_start);
    btnLayout->addWidget(m_stop);
    mainLayout->addLayout(btnLayout);

    m_progress = new QProgressBar;
    m_progress->setValue(0);
    mainLayout->addWidget(m_progress);

    m_status = new QLabel("Ready");
    mainLayout->addWidget(m_status);

    setLayout(mainLayout);

    connect(m_start, &QPushButton::clicked, this, &Controls::startProcess);
    connect(m_stop, &QPushButton::clicked, this, &Controls::stopProcess);
}

Controls::~Controls()
{
    if (m_thread)
    {
        m_thread->quit();
        m_thread->wait();
    }
}

bool Controls::parseXorValue(quint64 &value)
{
    QString text = m_xorValue->text().trimmed();
    int base = 10;

    if (m_bin->isChecked()) base = 2;
    else if (m_hex->isChecked()) base = 16;

    bool ok;
    value = text.toULongLong(&ok, base);
    return ok;
}

void Controls::startProcess()
{
    if (m_thread)
        return;

    quint64 xorValue;
    if (!parseXorValue(xorValue))
    {
        m_status->setText("Invalid XOR value!");
        return;
    }

    m_start->setEnabled(false);
    m_progress->setValue(0);
    m_progress->setMaximum(0);
    m_status->setText("Starting...");

    m_thread = new QThread;
    m_worker = new FileWorker;

    m_worker->setParameters(
        m_inputPath->text(),
        m_mask->text(),
        m_outputPath->text(),
        m_deleteInput->isChecked(),
        m_overwrite->isChecked(),
        xorValue
        );

    m_worker->moveToThread(m_thread);

    connect(m_thread, &QThread::started,
            m_worker, &FileWorker::process);

    connect(m_worker, &FileWorker::progressRangeChanged,
            m_progress, &QProgressBar::setMaximum);

    connect(m_worker, &FileWorker::progressChanged,
            m_progress, &QProgressBar::setValue);

    connect(m_worker, &FileWorker::statusChanged,
            m_status, &QLabel::setText);

    connect(m_worker, &FileWorker::finished,
            this, &Controls::workerFinished);

    connect(m_thread, &QThread::finished,
            m_worker, &QObject::deleteLater);

    connect(m_thread, &QThread::finished,
            m_thread, &QObject::deleteLater);

    m_thread->start();
}

void Controls::stopProcess()
{
    if (m_worker)
        m_worker->stop();
}

void Controls::workerFinished()
{
    m_thread->quit();
    m_thread = nullptr;
    m_worker = nullptr;

    m_start->setEnabled(true);
}
