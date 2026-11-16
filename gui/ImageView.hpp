#pragma once
#include <QLabel>
#include <QPixmap>

// Shows an image, scaled to fit the widget while keeping its proportions.
class ImageView : public QLabel {
public:
    explicit ImageView(QWidget* parent = nullptr);

    void setImage(const QImage& image);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void updatePixmap();

    QPixmap pixmap_;
};