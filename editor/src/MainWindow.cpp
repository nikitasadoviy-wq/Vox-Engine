#include <vox/ide/MainWindow.hpp>

#include <vox/ide/Lsp/LspClient.hpp>

#include <QAction>
#include <QDockWidget>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QJsonDocument>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProcess>
#include <QSettings>
#include <QStandardPaths>
#include <QStatusBar>
#include <QTabWidget>
#include <QTextDocument>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QWidget>

namespace vox::ide {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      m_lspClient(std::make_unique<lsp::LspClient>()) {
    setObjectName(QStringLiteral("VoxIDEMainWindow"));
    setWindowTitle(QStringLiteral("Vox IDE"));
    resize(1440, 900);

    BuildWorkspace();
    BuildMenus();

    QSettings settings;
    restoreGeometry(settings.value(QStringLiteral("window/geometry")).toByteArray());
    restoreState(settings.value(QStringLiteral("window/state")).toByteArray());

    connect(m_lspClient.get(), &lsp::LspClient::ServerStarted, this, [this] {
        AppendOutput(QStringLiteral("Language server process started."));
        statusBar()->showMessage(QStringLiteral("Language server process started"), 4000);
    });
    connect(m_lspClient.get(), &lsp::LspClient::ServerStopped, this, [this](int exitCode) {
        AppendOutput(QStringLiteral("Language server stopped (exit code %1).").arg(exitCode));
        statusBar()->showMessage(QStringLiteral("Language server stopped"), 4000);
    });
    connect(m_lspClient.get(), &lsp::LspClient::StandardErrorReceived, this, [this](const QString& message) {
        AppendOutput(QStringLiteral("[LSP stderr] %1").arg(message));
    });
    connect(m_lspClient.get(), &lsp::LspClient::ErrorOccurred, this, [this](const QString& message) {
        AppendOutput(QStringLiteral("[LSP] %1").arg(message));
        statusBar()->showMessage(QStringLiteral("Language server error"), 5000);
    });
    connect(m_lspClient.get(), &lsp::LspClient::MessageReceived, this,
            [this](const QJsonObject& message) {
                AppendOutput(QStringLiteral("[LSP] %1")
                                 .arg(QString::fromUtf8(QJsonDocument(message).toJson(QJsonDocument::Compact))));
            });

    AppendOutput(QStringLiteral("Vox IDE Foundation 0.1"));
    AppendOutput(QStringLiteral("The workspace shell is running. LSP initialization and editor intelligence are planned next."));
}

MainWindow::~MainWindow() {
    QSettings settings;
    settings.setValue(QStringLiteral("window/geometry"), saveGeometry());
    settings.setValue(QStringLiteral("window/state"), saveState());

    if (m_lspClient) {
        m_lspClient->Stop();
    }
}

void MainWindow::BuildMenus() {
    QMenu* fileMenu = menuBar()->addMenu(QStringLiteral("&File"));

    QAction* openAction = fileMenu->addAction(QStringLiteral("&Open File..."));
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::OpenFile);

    QAction* saveAction = fileMenu->addAction(QStringLiteral("&Save"));
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::SaveCurrentFile);

    fileMenu->addSeparator();
    QAction* exitAction = fileMenu->addAction(QStringLiteral("E&xit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu* toolsMenu = menuBar()->addMenu(QStringLiteral("&Tools"));
    QAction* startClangdAction = toolsMenu->addAction(QStringLiteral("Start clangd"));
    connect(startClangdAction, &QAction::triggered, this, &MainWindow::StartClangd);

    QAction* stopLanguageServerAction = toolsMenu->addAction(QStringLiteral("Stop Language Server"));
    connect(stopLanguageServerAction, &QAction::triggered, this, [this] {
        m_lspClient->Stop();
    });

    QMenu* helpMenu = menuBar()->addMenu(QStringLiteral("&Help"));
    QAction* aboutAction = helpMenu->addAction(QStringLiteral("About Vox IDE"));
    connect(aboutAction, &QAction::triggered, this, [this] {
        QMessageBox::about(this, QStringLiteral("About Vox IDE"),
                           QStringLiteral("Vox IDE 0.1\nGame development environment for Vox Engine."));
    });
}

void MainWindow::BuildWorkspace() {
    m_documents = new QTabWidget(this);
    m_documents->setDocumentMode(true);
    m_documents->setTabsClosable(true);
    m_documents->setMovable(true);
    setCentralWidget(m_documents);

    connect(m_documents, &QTabWidget::tabCloseRequested, this, [this](int index) {
        auto* editor = qobject_cast<QPlainTextEdit*>(m_documents->widget(index));
        if (editor != nullptr && editor->document()->isModified()) {
            const QMessageBox::StandardButton choice = QMessageBox::question(
                this,
                QStringLiteral("Unsaved document"),
                QStringLiteral("Save changes before closing this document?"),
                QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
                QMessageBox::Save
            );
            if (choice == QMessageBox::Cancel) {
                return;
            }
            if (choice == QMessageBox::Save) {
                m_documents->setCurrentIndex(index);
                SaveCurrentFile();
                if (editor->document()->isModified()) {
                    return;
                }
            }
        }

        QWidget* page = m_documents->widget(index);
        m_documents->removeTab(index);
        page->deleteLater();
    });

    m_projectTree = new QTreeWidget(this);
    m_projectTree->setHeaderLabels({QStringLiteral("Project")});
    m_projectTree->addTopLevelItem(new QTreeWidgetItem({QStringLiteral("Open a Vox project to begin")}));
    AddDockPanel(QStringLiteral("Project Explorer"), m_projectTree, Qt::LeftDockWidgetArea);

    auto* hierarchy = new QTreeWidget(this);
    hierarchy->setHeaderLabels({QStringLiteral("Entity")});
    hierarchy->addTopLevelItem(new QTreeWidgetItem({QStringLiteral("Scene Hierarchy")}));
    AddDockPanel(QStringLiteral("Scene Hierarchy"), hierarchy, Qt::LeftDockWidgetArea);

    auto* inspector = new QTreeWidget(this);
    inspector->setHeaderLabels({QStringLiteral("Property"), QStringLiteral("Value")});
    inspector->addTopLevelItem(new QTreeWidgetItem({QStringLiteral("Selection"), QStringLiteral("Nothing selected")}));
    AddDockPanel(QStringLiteral("Inspector"), inspector, Qt::RightDockWidgetArea);

    auto* contentBrowser = new QTreeWidget(this);
    contentBrowser->setHeaderLabels({QStringLiteral("Assets")});
    contentBrowser->addTopLevelItem(new QTreeWidgetItem({QStringLiteral("Content Browser")}));
    auto* contentDock = new QDockWidget(QStringLiteral("Content Browser"), this);
    contentDock->setObjectName(QStringLiteral("ContentBrowserDock"));
    contentDock->setWidget(contentBrowser);
    contentDock->setFeatures(QDockWidget::DockWidgetMovable |
                             QDockWidget::DockWidgetFloatable |
                             QDockWidget::DockWidgetClosable);
    addDockWidget(Qt::BottomDockWidgetArea, contentDock);

    m_output = new QPlainTextEdit(this);
    m_output->setReadOnly(true);
    m_output->setMaximumBlockCount(5000);
    m_output->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    AddDockPanel(QStringLiteral("Output"), m_output, Qt::BottomDockWidgetArea);

    auto* problems = new QTreeWidget(this);
    problems->setHeaderLabels({QStringLiteral("Problems")});
    problems->addTopLevelItem(new QTreeWidgetItem({QStringLiteral("No diagnostics yet")}));
    AddDockPanel(QStringLiteral("Problems"), problems, Qt::BottomDockWidgetArea);

    auto* console = new QPlainTextEdit(this);
    console->setReadOnly(true);
    console->setPlaceholderText(QStringLiteral("Runtime and editor console output will appear here."));
    AddDockPanel(QStringLiteral("Console"), console, Qt::BottomDockWidgetArea);

    tabifyDockWidget(contentDock, findChild<QDockWidget*>(QStringLiteral("OutputDock")));
    tabifyDockWidget(findChild<QDockWidget*>(QStringLiteral("OutputDock")),
                     findChild<QDockWidget*>(QStringLiteral("ProblemsDock")));
    tabifyDockWidget(findChild<QDockWidget*>(QStringLiteral("ProblemsDock")),
                     findChild<QDockWidget*>(QStringLiteral("ConsoleDock")));
    contentDock->raise();
}

void MainWindow::AddDockPanel(const QString& title, QWidget* widget, Qt::DockWidgetArea area) {
    auto* dock = new QDockWidget(title, this);
    QString objectName = title;
    objectName.remove(QLatin1Char(' '));
    objectName.append(QStringLiteral("Dock"));
    dock->setObjectName(objectName);
    dock->setWidget(widget);
    dock->setFeatures(QDockWidget::DockWidgetMovable |
                      QDockWidget::DockWidgetFloatable |
                      QDockWidget::DockWidgetClosable);
    addDockWidget(area, dock);
}

void MainWindow::OpenFile() {
    const QString path = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("Open Source File"),
        QString(),
        QStringLiteral("Source files (*.h *.hpp *.c *.cc *.cpp *.cxx *.rs *.glsl *.vert *.frag);;All files (*)")
    );
    if (path.isEmpty()) {
        return;
    }

    for (int index = 0; index < m_documents->count(); ++index) {
        auto* existing = qobject_cast<QPlainTextEdit*>(m_documents->widget(index));
        if (existing != nullptr && existing->property("filePath").toString() == path) {
            m_documents->setCurrentIndex(index);
            return;
        }
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, QStringLiteral("Open failed"), file.errorString());
        return;
    }

    auto* editor = new QPlainTextEdit(m_documents);
    editor->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    editor->setPlainText(QString::fromUtf8(file.readAll()));
    editor->document()->setModified(false);
    editor->setProperty("filePath", path);

    const int tabIndex = m_documents->addTab(editor, QFileInfo(path).fileName());
    m_documents->setCurrentIndex(tabIndex);

    connect(editor->document(), &QTextDocument::modificationChanged, this,
            [this, editor](bool modified) {
                const int index = m_documents->indexOf(editor);
                if (index >= 0) {
                    const QString name = QFileInfo(editor->property("filePath").toString()).fileName();
                    m_documents->setTabText(index, modified ? name + QLatin1Char('*') : name);
                }
            });

    AppendOutput(QStringLiteral("Opened %1").arg(QDir::toNativeSeparators(path)));
}

void MainWindow::SaveCurrentFile() {
    auto* editor = qobject_cast<QPlainTextEdit*>(m_documents->currentWidget());
    if (editor == nullptr) {
        return;
    }

    QString path = editor->property("filePath").toString();
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(this, QStringLiteral("Save Source File"));
        if (path.isEmpty()) {
            return;
        }
        editor->setProperty("filePath", path);
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(this, QStringLiteral("Save failed"), file.errorString());
        return;
    }

    const QByteArray contents = editor->toPlainText().toUtf8();
    if (file.write(contents) != contents.size()) {
        QMessageBox::warning(this, QStringLiteral("Save failed"), file.errorString());
        return;
    }

    editor->document()->setModified(false);
    const int index = m_documents->currentIndex();
    if (index >= 0) {
        m_documents->setTabText(index, QFileInfo(path).fileName());
    }
    AppendOutput(QStringLiteral("Saved %1").arg(QDir::toNativeSeparators(path)));
}

void MainWindow::StartClangd() {
    const QString clangdPath = QStandardPaths::findExecutable(QStringLiteral("clangd"));
    if (clangdPath.isEmpty()) {
        QMessageBox::information(
            this,
            QStringLiteral("clangd not found"),
            QStringLiteral("Install clangd and make sure it is available on PATH. The LSP client transport is present, but language-server initialization is not implemented yet.")
        );
        return;
    }

    if (!m_lspClient->Start(clangdPath, {QStringLiteral("--background-index")})) {
        AppendOutput(QStringLiteral("Could not start clangd."));
        return;
    }

    AppendOutput(QStringLiteral("Started %1").arg(QDir::toNativeSeparators(clangdPath)));
    AppendOutput(QStringLiteral("Note: LSP initialize/document synchronization will be implemented in the next milestone."));
}

void MainWindow::AppendOutput(const QString& message) {
    if (m_output != nullptr) {
        m_output->appendPlainText(message);
    }
}

} // namespace vox::ide
