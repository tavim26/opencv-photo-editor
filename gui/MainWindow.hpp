#pragma once
#include "photonflow/Pipeline.hpp"

#include <QMainWindow>
#include <opencv2/core.hpp>
#include <QFutureWatcher>
#include <QImage>

#include <string>

class ImageView;
class ParameterPanel;
class QAction;
class QListWidget;
class QPushButton;
class QToolButton;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    // Building the window
    void setupToolbar();
    void setupSidePanel();
    void setupStyle();

    // User actions
    void openImage();
    void saveImage();
    void addFilter(const std::string& typeId);
    void removeSelected();
    void moveSelected(int direction);

    // Keeping the screen in sync with the data
    void refreshList(photonflow::FilterId selectId);
    void onSelectionChanged();
    void updateButtons();
    void createPreview();
    void updatePreview();
    void startPreviewJob();
    void onPreviewReady();

    photonflow::FilterId currentFilterId() const;

    photonflow::Pipeline pipeline_;
    cv::Mat original_;
    cv::Mat preview_;

    ImageView* imageView_ = nullptr;
    QListWidget* filterList_ = nullptr;
    ParameterPanel* parameterPanel_ = nullptr;
    QToolButton* addButton_ = nullptr;
    QPushButton* upButton_ = nullptr;
    QPushButton* downButton_ = nullptr;
    QPushButton* removeButton_ = nullptr;
    QAction* showOriginalAction_ = nullptr;
    QFutureWatcher<QImage>* watcher_ = nullptr;  // tells when the background job ends
    bool updatePending_ = false;                 // true if something changed during a job
};