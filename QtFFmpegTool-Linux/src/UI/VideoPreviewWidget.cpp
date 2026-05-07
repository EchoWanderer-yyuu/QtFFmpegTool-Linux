#include "VideoPreviewWidget.h"
#include <QMediaPlayer>
#include <QVideoWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>

VideoPreviewWidget::VideoPreviewWidget(QWidget* parent)
    : QWidget(parent), m_player(new QMediaPlayer(this))
{
    QVBoxLayout* v = new QVBoxLayout(this);

    // Placeholder / thumbnail label
    m_thumbLabel = new QLabel("拖放文件到此处预览\n\n支持格式: MP4, MKV, AVI, MOV", this);
    m_thumbLabel->setAlignment(Qt::AlignCenter);
    m_thumbLabel->setMinimumHeight(200);
    m_thumbLabel->setStyleSheet("border: 1px solid #555; color: #888; font-size: 14px;");
    v->addWidget(m_thumbLabel);

    // Controls
    QHBoxLayout* ctrl = new QHBoxLayout;
    m_playBtn = new QPushButton("▶", this);
    m_seekSlider = new QSlider(Qt::Horizontal, this);
    m_timeLabel = new QLabel("00:00 / 00:00", this);
    ctrl->addWidget(m_playBtn);
    ctrl->addWidget(m_seekSlider, 1);
    ctrl->addWidget(m_timeLabel);
    v->addLayout(ctrl);

    setLayout(v);

    connect(m_playBtn, &QPushButton::clicked, this, [this]{
        if (m_player->playbackState() == QMediaPlayer::PlayingState)
            m_player->pause();
        else
            m_player->play();
    });

    connect(m_player, &QMediaPlayer::positionChanged, this, [this](qint64 pos){
        m_seekSlider->setValue(static_cast<int>(pos));
        QTime t(0,0); t = t.addMSecs(pos);
        QTime dur(0,0); dur = dur.addMSecs(m_player->duration());
        m_timeLabel->setText(t.toString("mm:ss") + " / " + dur.toString("mm:ss"));
    });

    connect(m_seekSlider, &QSlider::sliderMoved, m_player, &QMediaPlayer::setPosition);
}

VideoPreviewWidget::~VideoPreviewWidget() = default;

void VideoPreviewWidget::loadFile(const QString& path)
{
    QUrl url = QUrl::fromLocalFile(path);
    m_player->setSource(url);
    m_player->play();
}