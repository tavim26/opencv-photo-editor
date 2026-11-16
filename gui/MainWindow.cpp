#include "MainWindow.hpp"

#include "ImageConversion.hpp"
#include "ImageView.hpp"
#include "ParameterPanel.hpp"
#include "photonflow/FilterFactory.hpp"

#include <QAction>
#include <QFileDialog>
#include <QGuiApplication>
#include <QLabel>
#include <QListWidget>
#include <QMenu>
#include <QPushButton>
#include <QScrollArea>
#include <QStatusBar>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

#include <algorithm>
#include <exception>
#include <memory>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <utility>

namespace {

// The longest side of the preview image, in pixels.
constexpr int kPreviewMaxSide = 900;

QLabel* makeHeading(const QString& text) {

    QLabel* label = new QLabel(text);
    label->setObjectName("heading");
    return label;
}

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {

    setWindowTitle("PhotonFlow");
    resize(1200, 750);

    setupToolbar();
    setupSidePanel();
    setupStyle();

    watcher_ = new QFutureWatcher<QImage>(this);
    connect(watcher_, &QFutureWatcher<QImage>::finished, this, [this]() { onPreviewReady(); });

    refreshList(photonflow::kInvalidFilterId);
}

// Building the window

void MainWindow::setupToolbar() {

    QToolBar* toolbar = addToolBar("Main");
    toolbar->setMovable(false);

    QAction* openAction = toolbar->addAction("Open");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, [this]() { openImage(); });

    QAction* saveAction = toolbar->addAction("Save");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, [this]() { saveImage(); });

    toolbar->addSeparator();

    showOriginalAction_ = toolbar->addAction("Show original");
    showOriginalAction_->setCheckable(true);
    connect(showOriginalAction_, &QAction::toggled, this, [this]() { updatePreview(); });
}

void MainWindow::setupSidePanel() {

    imageView_ = new ImageView;

    QWidget* sidePanel = new QWidget;
    sidePanel->setObjectName("sidePanel");
    sidePanel->setFixedWidth(300);
    QVBoxLayout* sideLayout = new QVBoxLayout(sidePanel);
    sideLayout->setContentsMargins(12, 12, 12, 12);
    sideLayout->setSpacing(8);

    // --- Filter list ---
    sideLayout->addWidget(makeHeading("FILTERS"));

    filterList_ = new QListWidget;
    sideLayout->addWidget(filterList_, 1);

    // --- Buttons under the list ---
    addButton_ = new QToolButton;
    addButton_->setText("+ Add");
    addButton_->setPopupMode(QToolButton::InstantPopup);

    // The menu is built from the factory, so a new filter shows up automatically.
    QMenu* addMenu = new QMenu(addButton_);
    for (const std::string& typeId : photonflow::FilterFactory::availableTypeIds())
    {
        std::unique_ptr<photonflow::IFilter> sample = photonflow::FilterFactory::create(typeId);
        if (sample == nullptr)
        {
            continue;
        }
        QAction* action = addMenu->addAction(QString::fromStdString(sample->name()));
        connect(action, &QAction::triggered, this, [this, typeId]() { addFilter(typeId); });
    }
    addButton_->setMenu(addMenu);

    upButton_ = new QPushButton("Up");
    downButton_ = new QPushButton("Down");
    removeButton_ = new QPushButton("Remove");
    removeButton_->setShortcut(Qt::Key_Delete);

    QHBoxLayout* buttonRow = new QHBoxLayout;
    buttonRow->addWidget(addButton_);
    buttonRow->addWidget(upButton_);
    buttonRow->addWidget(downButton_);
    buttonRow->addWidget(removeButton_);
    sideLayout->addLayout(buttonRow);

    // --- Settings of the selected filter ---
    sideLayout->addSpacing(8);
    sideLayout->addWidget(makeHeading("SETTINGS"));

    parameterPanel_ = new ParameterPanel;

    QScrollArea* scrollArea = new QScrollArea;
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(parameterPanel_);
    sideLayout->addWidget(scrollArea, 1);

    // --- Central widget ---
    QWidget* central = new QWidget;
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(imageView_, 1);
    mainLayout->addWidget(sidePanel);
    setCentralWidget(central);

    // --- Connections ---
    connect(filterList_, &QListWidget::currentItemChanged, this,
            [this]() { onSelectionChanged(); });

    connect(filterList_, &QListWidget::itemChanged, this, [this](QListWidgetItem* item) {
        photonflow::IFilter* filter = pipeline_.get(item->data(Qt::UserRole).toInt());
        if (filter == nullptr)
        {
            return;
        }
        filter->setEnabled(item->checkState() == Qt::Checked);
        updatePreview();
    });

    connect(parameterPanel_, &ParameterPanel::changed, this, [this]() { updatePreview(); });
    connect(upButton_, &QPushButton::clicked, this, [this]() { moveSelected(-1); });
    connect(downButton_, &QPushButton::clicked, this, [this]() { moveSelected(1); });
    connect(removeButton_, &QPushButton::clicked, this, [this]() { removeSelected(); });
}

void MainWindow::setupStyle() {

    setStyleSheet(R"(
        QMainWindow, QWidget#sidePanel { background: #1e1f22; }
        QWidget { color: #dfe1e5; font-size: 13px; }
        QLabel#imageView { background: #16171a; color: #6f737a; }
        QLabel#heading { color: #8c9096; font-size: 11px; font-weight: bold; }
        QLabel#hint { color: #6f737a; }

        QToolBar { background: #2b2d30; border: none; padding: 4px; spacing: 6px; }
        QToolButton, QPushButton {
            background: #2b2d30; border: 1px solid #3c3f43;
            border-radius: 6px; padding: 6px 10px;
        }
        QToolButton:hover, QPushButton:hover { background: #3574f0; border-color: #3574f0; }
        QToolButton:checked { background: #3574f0; border-color: #3574f0; }
        QToolButton:disabled, QPushButton:disabled { color: #6f737a; background: #26282b; }
        QToolButton::menu-indicator { image: none; }

        QListWidget {
            background: #2b2d30; border: 1px solid #3c3f43;
            border-radius: 6px; padding: 4px; outline: none;
        }
        QListWidget::item { padding: 6px; border-radius: 4px; }
        QListWidget::item:selected { background: #3574f0; color: white; }

        QSlider::groove:horizontal { height: 4px; background: #3c3f43; border-radius: 2px; }
        QSlider::sub-page:horizontal { background: #3574f0; border-radius: 2px; }
        QSlider::handle:horizontal {
            background: #dfe1e5; width: 14px; height: 14px;
            margin: -5px 0; border-radius: 7px;
        }

        QScrollArea { border: none; background: transparent; }
        QScrollArea > QWidget > QWidget { background: transparent; }

        QMenu { background: #2b2d30; border: 1px solid #3c3f43; padding: 4px; }
        QMenu::item { padding: 6px 24px; border-radius: 4px; }
        QMenu::item:selected { background: #3574f0; }

        QStatusBar { background: #2b2d30; color: #8c9096; }
    )");
}

// User actions

void MainWindow::openImage() {

    const QString path = QFileDialog::getOpenFileName(
        this, "Open image", QString(), "Images (*.png *.jpg *.jpeg *.bmp *.tif *.tiff)");

    if (path.isEmpty())
    {
        return;
    }

    cv::Mat image = cv::imread(path.toStdString(), cv::IMREAD_COLOR);
    if (image.empty())
    {
        statusBar()->showMessage("Could not read: " + path);
        return;
    }

    original_ = image;
    createPreview();
    updatePreview();

    statusBar()->showMessage(QString("%1  (%2 x %3 px)").arg(path).arg(original_.cols).arg(original_.rows));
}

void MainWindow::saveImage() {

    if (original_.empty())
    {
        statusBar()->showMessage("Open an image first.");
        return;
    }

    const QString path = QFileDialog::getSaveFileName(
        this, "Save image", "result.png", "PNG (*.png);;JPEG (*.jpg);;BMP (*.bmp)");

    if (path.isEmpty())
    {
        return;
    }

    QGuiApplication::setOverrideCursor(Qt::WaitCursor);

    try
    {
        // Save uses the full size image, not the preview.
        const cv::Mat result = pipeline_.process(original_);

        if (cv::imwrite(path.toStdString(), result))
        {
            statusBar()->showMessage("Saved " + path);
        }
        else
        {
            statusBar()->showMessage("Could not write: " + path);
        }
    }
    catch (const std::exception& error)
    {
        statusBar()->showMessage(QString("Error: ") + error.what());
    }

    QGuiApplication::restoreOverrideCursor();
}

void MainWindow::addFilter(const std::string& typeId) {

    std::unique_ptr<photonflow::IFilter> filter = photonflow::FilterFactory::create(typeId);
    if (filter == nullptr)
    {
        return;
    }

    const photonflow::FilterId id = pipeline_.add(std::move(filter));
    refreshList(id);
    updatePreview();
}

void MainWindow::removeSelected() {

    const photonflow::FilterId id = currentFilterId();
    if (id == photonflow::kInvalidFilterId)
    {
        return;
    }

    const std::size_t index = pipeline_.indexOf(id);

    parameterPanel_->setFilter(nullptr);
    pipeline_.remove(id);

    photonflow::FilterId nextId = pipeline_.idAt(index);
    if (nextId == photonflow::kInvalidFilterId && index > 0)
    {
        nextId = pipeline_.idAt(index - 1);
    }

    refreshList(nextId);
    updatePreview();
}

void MainWindow::moveSelected(int direction) {

    const photonflow::FilterId id = currentFilterId();
    if (id == photonflow::kInvalidFilterId)
    {
        return;
    }

    const std::size_t index = pipeline_.indexOf(id);
    if (direction < 0 && index == 0)
    {
        return;
    }

    const std::size_t newIndex = (direction < 0) ? index - 1 : index + 1;

    if (pipeline_.moveTo(id, newIndex))
    {
        refreshList(id);
        updatePreview();
    }
}

// Keeping the screen in sync with the data

void MainWindow::refreshList(photonflow::FilterId selectId) {

    filterList_->blockSignals(true);
    filterList_->clear();

    for (std::size_t position = 0; position < pipeline_.size(); ++position)
    {
        const photonflow::FilterId id = pipeline_.idAt(position);
        const photonflow::IFilter* filter = pipeline_.get(id);

        QListWidgetItem* item = new QListWidgetItem(QString::fromStdString(filter->name()));
        item->setData(Qt::UserRole, id);  // remember which filter this row belongs to
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(filter->enabled() ? Qt::Checked : Qt::Unchecked);
        filterList_->addItem(item);

        if (id == selectId)
        {
            filterList_->setCurrentItem(item);
        }
    }

    filterList_->blockSignals(false);
    onSelectionChanged();
}

void MainWindow::onSelectionChanged() {

    parameterPanel_->setFilter(pipeline_.get(currentFilterId()));
    updateButtons();
}

void MainWindow::updateButtons() {

    const photonflow::FilterId id = currentFilterId();
    const bool hasSelection = (id != photonflow::kInvalidFilterId);
    const std::size_t index = pipeline_.indexOf(id);

    upButton_->setEnabled(hasSelection && index > 0);
    downButton_->setEnabled(hasSelection && index + 1 < pipeline_.size());
    removeButton_->setEnabled(hasSelection);
}

void MainWindow::createPreview() {

    const int longSide = std::max(original_.cols, original_.rows);

    if (longSide <= kPreviewMaxSide)
    {
        preview_ = original_;
        return;
    }

    const double scale = static_cast<double>(kPreviewMaxSide) / longSide;
    cv::resize(original_, preview_, cv::Size(), scale, scale, cv::INTER_AREA);
}

void MainWindow::updatePreview() {

    if (preview_.empty())
    {
        return;
    }

    // Showing the original needs no processing
    if (showOriginalAction_->isChecked())
    {
        imageView_->setImage(matToQImage(preview_));
        return;
    }

    // A job is already running
    if (watcher_->isRunning())
    {
        updatePending_ = true;
        return;
    }

    startPreviewJob();
}

void MainWindow::startPreviewJob() {

    updatePending_ = false;

    // The worker thread gets its own copy. It never touches pipeline
    std::shared_ptr<photonflow::Pipeline> pipelineCopy = std::make_shared<photonflow::Pipeline>(pipeline_.clone());
    const cv::Mat input = preview_;  // shallow copy

    // This lambda runs on another thread.
    auto work = [pipelineCopy, input]() {
        try
        {
            return matToQImage(pipelineCopy->process(input));
        }
        catch (const std::exception&)
        {
            return QImage();  // a null image means "failed"
        }
    };

    watcher_->setFuture(QtConcurrent::run(work));
}

void MainWindow::onPreviewReady() {

    const QImage result = watcher_->result();

    if (result.isNull())
    {
        statusBar()->showMessage("Processing failed.");
    }
    else if (!showOriginalAction_->isChecked())
    {
        imageView_->setImage(result);
    }

    if (updatePending_)
    {
        startPreviewJob();
    }
}

photonflow::FilterId MainWindow::currentFilterId() const {

    const QListWidgetItem* item = filterList_->currentItem();
    if (item == nullptr)
    {
        return photonflow::kInvalidFilterId;
    }
    return item->data(Qt::UserRole).toInt();
}