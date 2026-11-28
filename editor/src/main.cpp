#include <vox/ide/MainWindow.hpp>

#include <QApplication>
#include <QCoreApplication>

int main(int argc, char* argv[]) {
    QCoreApplication::setOrganizationName("VoxEngine");
    QCoreApplication::setApplicationName("VoxIDE");
    QCoreApplication::setApplicationVersion("0.1.0");

    QApplication application(argc, argv);

    vox::ide::MainWindow window;
    window.show();

    return application.exec();
}
