#ifndef FILEWORKER_H
#define FILEWORKER_H

#include <QObject>
#include <QDir>
#include <QFile>

class FileWorker : public QObject
{
    Q_OBJECT

public:
    explicit FileWorker(QObject *parent = nullptr);

    void setParameters(const QString &inputPath,
                       const QString &mask,
                       const QString &outputPath,
                       bool deleteInput,
                       bool overwrite,
                       quint64 xorValue);

signals:
    void progressRangeChanged(int maximum);
    void progressChanged(int value);
    void statusChanged(const QString &text);
    void finished();

public slots:
    void process();
    void stop();

private:
    QString m_inputPath;
    QString m_mask;
    QString m_outputPath;
    bool m_deleteInput;
    bool m_overwrite;
    quint64 m_xorValue;
    bool m_stopRequested;
};

#endif
