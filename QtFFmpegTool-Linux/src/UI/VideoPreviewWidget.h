#pragma once
#include <QWidget>
class QMediaPlayer;
class QVideoWidget;

class VideoPreviewWidget : public QWidget { Q_OBJECT
public:
    explicit VideoPreviewWidget(QWidget* parent = nullptr);
    ~VideoPreviewWidget();
    void loadFile(const QString& path);
    void setThumbnail(const QString& path);

private slots:
    void onPlayerStateChanged(int state);

private:
    QMediaPlayer*  m_player;
    QVideoWidget*  m_videoWidget;
    QLabel*        m_thumbLabel;
    QPushButton*   m_playBtn;
    QSlider*       m_seekSlider;
    QLabel*        m_timeLabel;
};