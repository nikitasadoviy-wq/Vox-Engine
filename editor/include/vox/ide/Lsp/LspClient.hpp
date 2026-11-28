#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>

namespace vox::ide::lsp {

class LspClient final : public QObject {
    Q_OBJECT

public:
    explicit LspClient(QObject* parent = nullptr);
    ~LspClient() override;

    LspClient(const LspClient&) = delete;
    LspClient& operator=(const LspClient&) = delete;

    [[nodiscard]] bool Start(const QString& program, const QStringList& arguments = {});
    void Stop();

    [[nodiscard]] bool IsRunning() const noexcept;
    [[nodiscard]] qint64 SendRequest(const QString& method, const QJsonObject& params = {});
    void SendNotification(const QString& method, const QJsonObject& params = {});

signals:
    void ServerStarted();
    void ServerStopped(int exitCode);
    void StandardErrorReceived(const QString& message);
    void MessageReceived(const QJsonObject& message);
    void ErrorOccurred(const QString& message);

private:
    void HandleStandardOutput();
    void HandleStandardError();
    void HandleProcessError(QProcess::ProcessError error);
    void SendMessage(const QJsonObject& message);
    void ParseIncomingMessages();

    QProcess m_process;
    QByteArray m_receiveBuffer;
    qint64 m_nextRequestId{1};
};

} // namespace vox::ide::lsp
