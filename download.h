#ifndef FILEDOWNLOADER_H
#define FILEDOWNLOADER_H

#include <QtCore/QByteArray>
#include <QtCore/QObject>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

class FileDownloader : public QObject {
    Q_OBJECT
public:
    explicit FileDownloader(QUrl imageUrl, QObject *parent = 0);
    virtual ~FileDownloader();
    QByteArray downloadedData() const;

signals:
    void downloaded();

private slots:
    void fileDownloaded(QNetworkReply *pReply);

private:
    QNetworkAccessManager m_WebCtrl;
    QByteArray m_DownloadedData;
};

#endif // FILEDOWNLOADER_H

class download : public QObject {
    Q_OBJECT

public:
    download(QObject *parent = 0);
    ~download();

public slots:

    void unsupportedContent(QNetworkReply *);
    void loadImage();

#if (defined WEBKIT)
    void go();
#endif
};