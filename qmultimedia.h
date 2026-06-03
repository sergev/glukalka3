# include <QtGui/QtGui> 


#if QT_VERSION <= 0x050000                                                                                                                                                                                                                                                                
# include <QtMultimedia/QAudioDeviceInfo>                                                                                                                                                                                                                                                 
# include <QtMultimedia/QAudioOutput>                                                                                                                          

class AudioTest : public QObject
{
    Q_OBJECT

public:
    AudioTest();

	int error;
	QIODevice * audio;

private:
    QAudioOutput *   m_audioOutput;
    QAudioFormat     m_format;
};

class Generator : public QIODevice
{
    Q_OBJECT
public:
    Generator();
    
    void start();
    void stop();

    qint64 readData(char *data, qint64 maxlen);
    qint64 writeData(const char *data, qint64 len);

private:
    qint64 m_pos;
    QByteArray m_buffer;
};



#else
#include <QtMultimedia/QAudioSink>
#include <QtMultimedia/QMediaDevices>

class Generator : public QIODevice
{
    Q_OBJECT

public:
    Generator();

    void start();
    void stop();

    qint64 readData(char* data, qint64 maxlen) override;
    qint64 writeData(const char* data, qint64 len) override;
    qint64 bytesAvailable() const override;
    qint64 size() const override { return m_buffer.size(); }


private:
    qint64 m_pos = 0;
    QByteArray m_buffer;
};

class AudioTest : public QObject
{
    Q_OBJECT

public:
     AudioTest();
    ~AudioTest();

    int error;

private:    
    void initializeAudio(const QAudioDevice& deviceInfo);

private:
    QMediaDevices* m_devices = nullptr;
    QTimer* m_pushTimer = nullptr;

    // Owned by layout    

    QScopedPointer<Generator> m_generator;
    QScopedPointer<QAudioSink> m_audioOutput;

    bool m_pullMode = true;

    
private slots:
    void toggleMode();
    void toggleSuspendResume();
};


#endif  

