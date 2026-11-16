#include "ImageView.hpp"

ImageView::ImageView(QWidget* parent) : QLabel(parent) {

    setObjectName("imageView");
    setAlignment(Qt::AlignCenter);
    setText("Open an image to start  (Ctrl+O)");

    // Without this, the label could never become smaller than the image.
    setMinimumSize(1, 1);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
}

void ImageView::setImage(const QImage& image) {

    pixmap_ = QPixmap::fromImage(image);
    updatePixmap();
}

void ImageView::resizeEvent(QResizeEvent* event) {

    QLabel::resizeEvent(event);
    updatePixmap();
}

void ImageView::updatePixmap() {

    if (pixmap_.isNull())
    {
        return;
    }
    setPixmap(pixmap_.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
}