#include "ParameterPanel.hpp"

#include <QLabel>
#include <QSlider>
#include <QVBoxLayout>

#include <cmath>

namespace {

constexpr int kSliderSteps = 1000;

int valueToSlider(const photonflow::FilterParameter& parameter) {

    const double range = parameter.maxValue - parameter.minValue;
    if (range <= 0.0)
    {
        return 0;
    }
    const double fraction = (parameter.value - parameter.minValue) / range;
    return static_cast<int>(std::lround(fraction * kSliderSteps));
}

}  // namespace

ParameterPanel::ParameterPanel(QWidget* parent) : QWidget(parent) {

    layout_ = new QVBoxLayout(this);
    layout_->setContentsMargins(0, 0, 0, 0);
    layout_->setSpacing(12);
}

void ParameterPanel::setFilter(photonflow::IFilter* filter) {

    clearRows();
    filter_ = filter;

    if (filter_ == nullptr)
    {
        addMessage("Select a filter to edit its settings.");
    }
    else if (filter_->parameters().empty())
    {
        addMessage("This filter has no settings.");
    }
    else
    {
        for (const photonflow::FilterParameter& parameter : filter_->parameters())
        {
            addParameterRow(parameter);
        }
    }

    layout_->addStretch();
}

void ParameterPanel::clearRows() {

    while (QLayoutItem* item = layout_->takeAt(0))
    {
        if (QWidget* widget = item->widget())
        {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
}

void ParameterPanel::addMessage(const QString& text) {

    QLabel* label = new QLabel(text);
    label->setObjectName("hint");
    label->setWordWrap(true);
    layout_->addWidget(label);
}

void ParameterPanel::addParameterRow(const photonflow::FilterParameter& parameter) {

    QWidget* row = new QWidget;
    QVBoxLayout* rowLayout = new QVBoxLayout(row);
    rowLayout->setContentsMargins(0, 0, 0, 0);
    rowLayout->setSpacing(4);

    QLabel* nameLabel = new QLabel(QString::fromStdString(parameter.label));
    QLabel* valueLabel = new QLabel(QString::number(parameter.value, 'f', 2));
    valueLabel->setAlignment(Qt::AlignRight);

    QHBoxLayout* titleLayout = new QHBoxLayout;
    titleLayout->addWidget(nameLabel, 1);
    titleLayout->addWidget(valueLabel);

    QSlider* slider = new QSlider(Qt::Horizontal);
    slider->setRange(0, kSliderSteps);
    slider->setValue(valueToSlider(parameter));

    rowLayout->addLayout(titleLayout);
    rowLayout->addWidget(slider);
    layout_->addWidget(row);

    // Copies for the lambda below.
    const std::string key = parameter.key;
    const double minValue = parameter.minValue;
    const double maxValue = parameter.maxValue;

    connect(slider, &QSlider::valueChanged, this,
            [this, key, minValue, maxValue, valueLabel](int position) {
                const double value = minValue + (maxValue - minValue) * position / kSliderSteps;

                filter_->setParameter(key, value);
                valueLabel->setText(QString::number(value, 'f', 2));
                emit changed();
            });
}