#include <QCursor>
#include <QElapsedTimer>
#include <QFocusEvent>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QOpenGLWindow>
#include <QSurfaceFormat>
#include <QTimer>

#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>

#include "engine_scene.h"

class EngineWindow : public QOpenGLWindow {
public:
    EngineWindow(std::string objfile, bool debug, bool screenshot)
        : scene(std::make_unique<EngineScene>(std::move(objfile), debug, screenshot))
    {
        setTitle("OpenGL Engine");
        resize(800, 600);
        connect(&timer, &QTimer::timeout, this, [this] { update(); });
        timer.start(16);
        elapsed.start();
        frameTime.start();
    }

    ~EngineWindow() override
    {
        if (context()) {
            makeCurrent();
            scene.reset();
            doneCurrent();
        }
    }

protected:
    void initializeGL() override
    {
        if (!scene->initialize()) {
            QTimer::singleShot(0, qApp, [] { QCoreApplication::exit(1); });
            return;
        }
        updateViewport();
        frameTime.restart();
    }

    void resizeGL(int, int) override
    {
        updateViewport();
        if (mouseCaptured) centerCursor();
    }

    void paintGL() override
    {
        scene->render(static_cast<float>(frameTime.restart()) / 1000.0f,
                      static_cast<long long>(elapsed.elapsed()));
    }

    void keyPressEvent(QKeyEvent* event) override
    {
        if (event->key() == Qt::Key_Escape) {
            close();
        } else {
            scene->keyPress(event->key(), event->isAutoRepeat());
        }
    }

    void keyReleaseEvent(QKeyEvent* event) override
    {
        scene->keyRelease(event->key(), event->isAutoRepeat());
    }

    void focusInEvent(QFocusEvent* event) override
    {
        QOpenGLWindow::focusInEvent(event);
        mouseCaptured = setMouseGrabEnabled(true);
        if (!mouseCaptured) {
            std::fprintf(stderr, "Failed to capture mouse for camera controls\n");
            return;
        }
        setCursor(Qt::BlankCursor);
        centerCursor();
    }

    void focusOutEvent(QFocusEvent* event) override
    {
        scene->clearKeys();
        if (mouseCaptured) setMouseGrabEnabled(false);
        mouseCaptured = false;
        unsetCursor();
        QOpenGLWindow::focusOutEvent(event);
    }

    void mouseMoveEvent(QMouseEvent* event) override
    {
        if (!mouseCaptured) return;
        QPoint offset = event->globalPosition().toPoint() - cursorCenter();
        if (offset.isNull()) return;
        scene->mouseMotion(static_cast<float>(offset.x()), -static_cast<float>(offset.y()));
        centerCursor();
    }

private:
    QPoint cursorCenter() const
    {
        return mapToGlobal(QPoint(width() / 2, height() / 2));
    }

    void centerCursor()
    {
        QCursor::setPos(cursorCenter());
    }

    void updateViewport()
    {
        if (height() <= 0) return;
        const int pixelWidth = qRound(width() * devicePixelRatio());
        const int pixelHeight = qRound(height() * devicePixelRatio());
        scene->resize(pixelWidth, pixelHeight);
    }

    bool mouseCaptured = false;
    QTimer timer;
    QElapsedTimer elapsed;
    QElapsedTimer frameTime;
    std::unique_ptr<EngineScene> scene;
};

int main(int argc, char* argv[])
{
    bool debug = false;
    bool screenshot = false;
    bool fullscreen = false;
    std::string objdirpath = "./assets/models/radio";
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-s" || arg == "--screenshot") screenshot = true;
        else if (arg == "-d" || arg == "--debug") debug = true;
        else if (arg == "-f" || arg == "--fullscreen") fullscreen = true;
        else if (arg == "--data") {
            if (++i >= argc) {
                std::fprintf(stderr, "--data requires a model directory\n");
                return 1;
            }
            objdirpath = argv[i];
        }
    }

    qputenv("QT_QPA_PLATFORM", "xcb");
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(format);
    QGuiApplication app(argc, argv);
    if (QGuiApplication::platformName() != "xcb") {
        std::fprintf(stderr, "Mouse capture requires the Qt XCB platform (X11/XWayland)\n");
        return 1;
    }

    std::filesystem::path dir(objdirpath);
    std::string objfile = (dir / (dir.filename().string() + ".obj")).string();
    EngineWindow window(objfile, debug, screenshot);
    if (fullscreen) window.showFullScreen();
    else window.show();
    return app.exec();
}
