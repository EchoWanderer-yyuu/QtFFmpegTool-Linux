#pragma once
#include <QtPlugin>
#include <QString>

class PluginInterface {
public:
    virtual ~PluginInterface() = default;
    virtual QString name()        const = 0;
    virtual QString version()      const = 0;
    virtual QString description()  const = 0;
    virtual void initialize() = 0;
    virtual bool supportsExtension(const QString&) const { return false; }
};

#define PluginInterface_iid "com.qtffmpegtool.plugininterface/1.0"
Q_DECLARE_INTERFACE(PluginInterface, PluginInterface_iid)