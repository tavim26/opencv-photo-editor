#pragma once
#include "photonflow/IFilter.hpp"

#include <QWidget>

class QVBoxLayout;

class ParameterPanel : public QWidget {
    Q_OBJECT

public:
    explicit ParameterPanel(QWidget* parent = nullptr);

    void setFilter(photonflow::IFilter* filter);

    signals:
        void changed();

private:
    void clearRows();
    void addMessage(const QString& text);
    void addParameterRow(const photonflow::FilterParameter& parameter);

    QVBoxLayout* layout_;
    photonflow::IFilter* filter_ = nullptr;
};