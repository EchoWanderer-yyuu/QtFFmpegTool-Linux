#pragma once
#include <QWidget>
#include <QMap>
#include <QVariant>

class TaskSettingsWidget : public QWidget { Q_OBJECT
public:
    explicit TaskSettingsWidget(QWidget* parent = nullptr);
    QMap<QString,QVariant> currentParams() const;

private slots:
    void onTaskTypeChanged(int idx);

private:
    void setupUi();
    QComboBox*   m_taskType;
    QComboBox*   m_codec;
    QComboBox*   m_preset;
    QSpinBox*    m_crf;
    QLineEdit*   m_bitrate;
    QCheckBox*   m_fastMode;
    QComboBox*   m_audioCodec;
    QComboBox*   m_sampleRate;
    QSpinBox*    m_scaleW;
    QSpinBox*    m_scaleH;
    QCheckBox*   m_useScale;
    QGroupBox*   m_videoGroup;
    QGroupBox*   m_audioGroup;
    QGroupBox*   m_scaleGroup;
};