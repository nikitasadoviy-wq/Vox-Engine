#pragma once

#include <QMainWindow>
#include <QString>

#include <memory>

class QPlainTextEdit;
class QTabWidget;
class QTreeWidget;

namespace vox::ide::lsp {
class LspClient;
}

namespace vox::ide {

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    void BuildMenus();
    void BuildWorkspace();
    void AddDockPanel(const QString& title, QWidget* widget, Qt::DockWidgetArea area);
    void OpenFile();
    void SaveCurrentFile();
    void StartClangd();
    void AppendOutput(const QString& message);

    QTabWidget* m_documents{nullptr};
    QPlainTextEdit* m_output{nullptr};
    QTreeWidget* m_projectTree{nullptr};
    std::unique_ptr<lsp::LspClient> m_lspClient;
};

} // namespace vox::ide
