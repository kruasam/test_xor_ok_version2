#include "fileworker.h"
#include <QDir>

FileWorker::FileWorker(QObject *parent)
    : QObject(parent),
    m_deleteInput(false),
    m_overwrite(true),
    m_xorValue(0),
    m_stopRequested(false)
{
}

void FileWorker::setParameters(const QString &inputPath,
                               const QString &mask,
                               const QString &outputPath,
                               bool deleteInput,
                               bool overwrite,
                               quint64 xorValue)
{
    m_inputPath = inputPath;
    m_mask = mask;
    m_outputPath = outputPath;
    m_deleteInput = deleteInput;
    m_overwrite = overwrite;
    m_xorValue = xorValue;
    m_stopRequested = false;
}

void FileWorker::stop()
{
    m_stopRequested = true;
}

void FileWorker::process()
{
    QDir inputDir(m_inputPath);
    if (!inputDir.exists())
    {
        emit statusChanged("Input folder not found");
        emit finished();
        return;
    }

    QDir outputDir(m_outputPath);
    if (!outputDir.exists())
    {
        // Создаем папку автоматически
        if (!QDir().mkpath(m_outputPath))
        {
            emit statusChanged("Cannot create output folder");
            emit finished();
            return;
        }
    }

    QStringList files = inputDir.entryList(QStringList() << m_mask, QDir::Files);
    int totalFiles = files.size();

    if (totalFiles == 0)
    {
        emit statusChanged("No files found");
        emit finished();
        return;
    }

    emit progressRangeChanged(totalFiles);
    emit progressChanged(0);
    emit statusChanged("Processing...");

    int index = 0;

    for (const QString &fileName : files)
    {
        if (m_stopRequested)
            break;

        emit statusChanged("Processing: " + fileName);

        QFile inputFile(inputDir.filePath(fileName));
        if (!inputFile.open(QIODevice::ReadOnly))
        {
            index++;
            emit progressChanged(index);
            continue;
        }

        QByteArray data = inputFile.readAll();
        inputFile.close();

        // безопасный XOR
        for (int i = 0; i < data.size(); ++i)
        {
            char keyByte = static_cast<char>((m_xorValue >> ((i % 8) * 8)) & 0xFF);
            data[i] = static_cast<char>(data[i] ^ keyByte);
        }

        QString outFileName = fileName;
        QString fullOutPath = outputDir.filePath(outFileName);

        if (!m_overwrite)
        {
            int counter = 1;
            while (QFile::exists(fullOutPath))
            {
                outFileName = QString::number(counter) + "_" + fileName;
                fullOutPath = outputDir.filePath(outFileName);
                counter++;
            }
        }

        QFile outputFile(fullOutPath);
        if (outputFile.open(QIODevice::WriteOnly))
        {
            outputFile.write(data);
            outputFile.close();
        }

        if (m_deleteInput)
            QFile::remove(inputDir.filePath(fileName));

        index++;
        emit progressChanged(index);
    }

    if (m_stopRequested)
        emit statusChanged("Stopped by user");
    else
        emit statusChanged("Done");

    emit finished();
}
