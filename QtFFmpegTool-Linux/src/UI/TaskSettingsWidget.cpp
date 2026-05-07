#include "TaskSettingsWidget.h"
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QFormLayout>
#include <QVBoxLayout>

TaskSettingsWidget::TaskSettingsWidget(QWidget* parent) : QWidget(parent) { setupUi(); }

void TaskSettingsWidget::setupUi()
{
    QVBoxLayout* main = new QVBoxLayout(this);

    // Task type selector
    QGroupBox* taskTypeBox = new QGroupBox("任务类型", this);
    m_taskType = new QComboBox(this);
    m_taskType->addItems({"视频转码", "音频提取", "格式转换"});
    connect(m_taskType, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TaskSettingsWidget::onTaskTypeChanged);
    QFormLayout* tl = new QFormLayout(taskTypeBox);
    tl->addRow("类型:", m_taskType);
    main->addWidget(taskTypeBox);

    // Video settings
    m_videoGroup = new QGroupBox("视频设置", this);
    m_codec  = new QComboBox(this);
    m_codec->addItems({"libx264 (H.264)", "libx265 (HEVC)", "libvpx-vp9 (VP9)", "copy"});
    m_preset = new QComboBox(this);
    m_preset->addItems({"ultrafast","superfast","veryfast","faster","fast","medium","slow","slower","veryslow"});
    m_preset->setCurrentText("medium");
    m_crf    = new QSpinBox(this);
    m_crf->setRange(0, 51);
    m_crf->setValue(23);
    m_crf->setToolTip("CRF: 0=无损, 23=默认, 51=最差");
    m_bitrate = new QLineEdit(this);
    m_bitrate->setPlaceholderText("如 2M (留空则用CRF)");
    QFormLayout* vl = new QFormLayout(m_videoGroup);
    vl->addRow("编码器:", m_codec);
    vl->addRow("速度预设:", m_preset);
    vl->addRow("CRF质量:", m_crf);
    vl->addRow("码率:", m_bitrate);
    main->addWidget(m_videoGroup);

    // Scale settings
    m_scaleGroup = new QGroupBox("分辨率设置", this);
    m_useScale = new QCheckBox("启用缩放", this);
    m_scaleW = new QSpinBox(this); m_scaleW->setRange(1,7680); m_scaleW->setValue(1920);
    m_scaleH = new QSpinBox(this); m_scaleH->setRange(1,4320); m_scaleH->setValue(1080);
    QFormLayout* sl = new QFormLayout(m_scaleGroup);
    sl->addRow("", m_useScale);
    sl->addRow("宽:", m_scaleW);
    sl->addRow("高:", m_scaleH);
    main->addWidget(m_scaleGroup);

    // Audio settings
    m_audioGroup = new QGroupBox("音频设置", this);
    m_audioCodec  = new QComboBox(this);
    m_audioCodec->addItems({"libmp3lame (MP3)", "aac", "libvorbis (OGG)", "flac", "wav", "copy"});
    m_sampleRate = new QComboBox(this);
    m_sampleRate->addItems({"44100", "48000", "96000"});
    QFormLayout* al = new QFormLayout(m_audioGroup);
    al->addRow("编码器:", m_audioCodec);
    al->addRow("采样率:", m_sampleRate);
    main->addWidget(m_audioGroup);

    // Fast mode
    m_fastMode = new QCheckBox("快速模式 (直接复制流，不重新编码)", this);
    m_fastMode->setChecked(true);
    main->addWidget(m_fastMode);

    main->addStretch();
    setLayout(main);
}

QMap<QString,QVariant> TaskSettingsWidget::currentParams() const
{
    QMap<QString,QVariant> p;
    switch (m_taskType->currentIndex()) {
        case 0: // video transcode
            p["codec"] = m_codec->currentText().split(' ').first();
            p["preset"] = m_preset->currentText();
            p["crf"]    = m_crf->value();
            if (!m_bitrate->text().isEmpty()) p["bitrate_v"] = m_bitrate->text();
            if (m_useScale->isChecked()) {
                p["scale_w"] = m_scaleW->value();
                p["scale_h"] = m_scaleH->value();
            }
            p["audio_codec"] = m_audioCodec->currentText().split(' ').first();
            break;
        case 1: // audio extract
            p["audio_only"] = true;
            p["codec"]   = m_audioCodec->currentText().split(' ').first();
            p["bitrate"] = "192k";
            break;
        case 2: // format convert
            p["fast"] = m_fastMode->isChecked();
            break;
    }
    return p;
}

void TaskSettingsWidget::onTaskTypeChanged(int idx)
{
    bool isAudio = (idx == 1);
    m_videoGroup->setEnabled(!isAudio);
    m_audioGroup->setEnabled(true);
    m_fastMode->setEnabled(idx == 2);
}